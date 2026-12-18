r"""Pictures with words, in another language: lang/<lang>/images.txt -> <game>/Lang/<lang>/.

    python -I tools/langimg.py <game dir> <lang> [--sheet FILE] [IDB_NAME ...]

The game draws some words inside its pictures (buttons, titles, labels). For each
picture named in lang/<lang>/images.txt this takes the resource (src/res, as in
Homeland.rc) and its HD twin (<game>/Images/HD/res/<ID>.png), paints the English
words over with the picture's own background, writes the translation in their
place and saves
    <game>/Lang/<lang>/res/<ID>.bmp              same depth and palette as the resource
    <game>/Lang/<lang>/Images/HD/res/<ID>.png    the HD twin, drawn at twice the size
which the game takes instead (src/Dibitmap.cpp, src/DDObjects.cpp: LangFile).

A line is
    IDB_A[,IDB_B...] x0,y0,x1,y1 [options] = English = Translation
- the pictures share the layout (the up, down and disabled looks of a button);
- the box (1x pixels, x1 and y1 excluded) holds the English words and nothing
  else that must stay: all of it is painted over;
- the English words set the size: the translation gets the height the English
  words would have in the chosen font, and is squeezed (down to 70%), then made
  smaller, to fit the width;
- the colours of the letters (row by row, for their shading) and of their
  shadow come from the English words.
Options:
    medieval (default) | goudy | arial | serif   the font (tools/fonts, Windows fonts)
    left | center (default) | right             placement on the English words
    w=N      width the translation may take (1x pixels; default: the box's, less 2)
    size=F   capitals F times as high as the English words (default 0.85)
    h=N      capitals N pixels high (1x), whatever the English words' size
    ink=light|dark|colour   the letters are lighter or darker than the ground, or
             told from it by their colour (found by itself)
    dx=N dy=N    move the translation
    bold=F   thicker letters: an outline of F times the font size (default 0.012)
    key      the picture is drawn with a transparent colour behind the words:
             the box is filled with it and the letters have hard edges (the HD
             twin gets alpha)
    noshadow     no shadow under the letters
    boxcentre    centred on the box, not on the English words
--sheet FILE saves every picture made, English above translation, at HD size.
"""
import argparse
import re
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageFilter, ImageFont

REPO = Path(__file__).resolve().parent.parent
FONTS = {
    'medieval': REPO / 'tools' / 'fonts' / 'Metamorphous-Regular.ttf',
    'goudy': REPO / 'tools' / 'fonts' / 'SortsMillGoudy-Regular.ttf',
    'arial': Path('C:/Windows/Fonts/arialbd.ttf'),
    'serif': Path('C:/Windows/Fonts/BOOKOSB.TTF'),
}
LUM = np.array([0.3, 0.59, 0.11])


def resources():
    ids, files = {}, {}
    for line in open(REPO / 'src' / 'resource.h', encoding='latin-1'):
        m = re.match(r'#define\s+(IDB_\w+)\s+(\d+)', line)
        if m:
            ids[m.group(1)] = int(m.group(2))
    for line in open(REPO / 'src' / 'Homeland.rc', encoding='latin-1'):
        m = re.match(r'(IDB_\w+)\s+BITMAP\s+(?:DISCARDABLE\s+)?"([^"]+)"', line)
        if m:
            files[m.group(1)] = REPO / 'src' / m.group(2).replace('\\\\', '/')
    return ids, files


def parse_label(line, where):
    """'pictures box options = English = translation' -> ([picture, ...], label)."""
    try:
        left, english, words = (s.strip() for s in line.split(' = '))
    except ValueError:
        sys.exit(f'{where}: not "pictures box options = English = translation"')
    parts = left.split()
    label = {'line': where, 'english': english, 'words': words, 'font': 'medieval', 'align': 'center',
             'w': None, 'dx': 0, 'dy': 0, 'key': False, 'shadow': True, 'bold': 0.012, 'size': 0.85, 'h': None, 'ink': None, 'boxcentre': False}
    if len(parts) < 2 or not re.fullmatch(r'\d+,\d+,\d+,\d+', parts[1]):
        sys.exit(f'{where}: no box')
    label['box'] = tuple(int(v) for v in parts[1].split(','))
    for p in parts[2:]:
        k, _, v = p.partition('=')
        if p in FONTS:
            label['font'] = p
        elif p in ('left', 'center', 'right'):
            label['align'] = p
        elif k == 'ink' and v in ('light', 'dark', 'colour'):
            label[k] = v
        elif k in ('w', 'dx', 'dy', 'h') and re.fullmatch(r'-?\d+', v):
            label[k] = int(v)
        elif k in ('bold', 'size') and re.fullmatch(r'\d*\.?\d+', v):
            label[k] = float(v)
        elif p == 'key':
            label['key'] = True
        elif p == 'boxcentre':
            label['boxcentre'] = True
        elif p == 'noshadow':
            label['shadow'] = False
        else:
            sys.exit(f'{where}: what is {p!r}?')
    return parts[0].split(','), label


def read_spec(lang):
    """{picture: [label, ...]} in the order of the file."""
    spec = {}
    path = REPO / 'lang' / lang / 'images.txt'
    for n, line in enumerate(path.read_text('utf-8').split('\n'), 1):
        if not line.strip() or line.lstrip().startswith('#'):
            continue
        names, label = parse_label(line, f'{path}:{n}')
        for name in names:
            spec.setdefault(name, []).append(label)
    return spec


class Ink:
    """The English words in a box: where they are, their colours row by row, their shadow's."""

    def __init__(self, a, box, scale=1, side=None):
        h, w, _ = a.shape
        x0, y0, x1, y1 = box
        part = a[y0:y1, x0:x1]
        # each row's background: its typical colour in the box (the words take less than half)
        bg = np.median(part, axis=1)
        d = np.abs(part - bg[:, None, :]).sum(axis=2)
        # light and dark by the strongest channel: red letters on grey are "light", shadows dark
        lum, bglum = part.max(axis=2), bg.max(axis=1)
        far = d >= max(45, np.percentile(d, 85))
        light = (lum > bglum[:, None]) & far
        dark = (lum < bglum[:, None]) & far
        self.light = side != 'dark' if side else light.sum() >= dark.sum()
        ink = light if self.light else dark
        # coloured letters on grey stone: the colour tells them from the stone's grain
        chroma = part.max(axis=2) - part.min(axis=2)
        if side == 'colour':
            top = np.percentile(chroma, 97)
            ink = chroma > np.median(chroma) + (top - np.median(chroma)) * 0.35
        elif ink.any() and np.median(chroma[ink]) - np.median(chroma) > 30:
            ink = chroma > np.median(chroma) + (np.median(chroma[ink]) - np.median(chroma)) * 0.35
        rows = ink.sum(axis=1)
        band = rows >= max(1, rows.max() * 0.1)
        ys = np.nonzero(band)[0]
        if len(ys) == 0:
            sys.exit(f'no words in box {box}')
        # (the size comes from the rows with many letter pixels; tails below them are still painted over)
        xs = np.nonzero((ink & band[:, None]).sum(axis=0) >= 1)[0]
        self.top, self.bottom = y0 + int(ys.min()), y0 + int(ys.max()) + 1
        self.left, self.right = x0 + int(xs.min()), x0 + int(xs.max()) + 1
        # the shadow: darker pixels next to the letters
        near = np.asarray(Image.fromarray((ink * 255).astype(np.uint8)).filter(ImageFilter.MaxFilter(6 * scale + 1))) > 0
        shade = near & ~ink & (lum < bglum[:, None] - 12) if self.light else near & ~ink & (lum > bglum[:, None] + 12)
        # what gets painted over: the letters and their shadow, a little wider
        cover = Image.fromarray(((ink | shade) * 255).astype(np.uint8)).filter(ImageFilter.MaxFilter(2 * scale + 1))
        self.cover = np.zeros((h, w), bool)
        self.cover[y0:y1, x0:x1] = np.asarray(cover) > 0
        overall = np.median(part[ink], axis=0)
        self.rows = {}
        for i in range(part.shape[0]):
            px = part[i][ink[i]]
            self.rows[y0 + i] = np.median(px, axis=0) if len(px) >= 2 else None
        known = [y for y, c in self.rows.items() if c is not None]
        for y in self.rows:  # rows without ink: the nearest row's colour
            if self.rows[y] is None:
                self.rows[y] = self.rows[min(known, key=lambda k: abs(k - y))] if known else overall
        self.shadow = np.median(part[shade], axis=0) if shade.sum() >= 4 else bg.mean(axis=0) * 0.35
        if not self.light:  # dark letters: their "shadow" is a light edge, keep it subtle
            self.shadow = (self.shadow + bg.mean(axis=0)) / 2

    def colour(self, y):
        y = min(max(y, self.top), self.bottom - 1)
        return self.rows.get(y, next(iter(self.rows.values())))


def erase(a, box, cover, key=None):
    """Paints over the words: each covered pixel takes the colour its row has on
    either side of the letters (the grain of wood and stone runs along the rows),
    then the patch is softened up and down."""
    x0, y0, x1, y1 = box
    out = a.copy()
    if key is not None:
        out[y0:y1, x0:x1] = key
        return out
    xs = np.arange(a.shape[1])
    for y in range(y0, y1):
        hole = cover[y]
        if not hole.any():
            continue
        keep = ~hole
        if not keep.any():
            continue
        for c in range(3):
            out[y, hole, c] = np.interp(xs[hole], xs[keep], a[y, keep, c])
    soft = np.asarray(Image.fromarray(np.clip(out, 0, 255).astype(np.uint8)).filter(ImageFilter.BoxBlur(1)), dtype=float)
    vert = out.copy()
    vert[1:-1] = (out[:-2] + out[1:-1] * 2 + out[2:]) / 4
    patch = cover[..., None]
    return np.where(patch, vert * 0.7 + soft * 0.3, out)


SS = 4  # the words are drawn this many times larger, then scaled down


def font_for(name, height, english):
    """The font size at which the English words' capitals (or, without capitals,
    the words) are `height` pixels high: the game's lettering is all of one height."""
    ref = 'H' if any(c.isupper() for c in english) else english
    lo, hi = 4, 2000
    while lo < hi:
        mid = (lo + hi + 1) // 2
        l, t, r, b = ImageFont.truetype(str(FONTS[name]), mid).getbbox(ref)
        if b - t <= height:
            lo = mid
        else:
            hi = mid - 1
    return lo


def words_mask(label, ink, scale, size_wh, room):
    """The translation as an L mask (0..1) the size of the picture, its capitals'
    feet on the English words' bottom row."""
    W, H = size_wh
    path = str(FONTS[label['font']])
    if label['h']:
        size = font_for(label['font'], label['h'] * scale * SS, 'H')
    else:
        size = font_for(label['font'], (ink.bottom - ink.top) * SS * label['size'], label['english'])
    while True:
        font = ImageFont.truetype(path, size)
        stroke = round(size * label['bold'])
        l, t, r, b = font.getbbox(label['words'], stroke_width=stroke)
        squeeze = min(1.0, room * SS / max(1, r - l))
        if squeeze >= 0.7 or size <= 5 * SS:
            break
        size -= 1
    hl, ht, hr, hb = font.getbbox('H', stroke_width=stroke)
    pad = 4 * SS
    img = Image.new('L', (r - l + 2 * pad, H * SS), 0)
    oy = (ink.bottom + label['dy'] * scale) * SS - hb
    ImageDraw.Draw(img).text((pad - l, oy), label['words'], font=font, fill=255, stroke_width=stroke, stroke_fill=255)
    img = img.resize((max(1, round(img.width * squeeze / SS)), H), Image.LANCZOS)
    out = Image.new('L', (W, H), 0)
    if label['align'] == 'left':
        x = ink.left - round(pad * squeeze / SS)
    elif label['align'] == 'right':
        x = ink.right - img.width + round(pad * squeeze / SS)
    elif label['boxcentre']:
        x0, _, x1, _ = (v * scale for v in label['box'])
        x = round((x0 + x1) / 2 - img.width / 2)
    else:
        x = round((ink.left + ink.right) / 2 - img.width / 2)
    out.paste(img, (x + label['dx'] * scale, 0))
    return np.asarray(out, dtype=float) / 255


def draw(a, label, ink, mask, scale):
    h, w, _ = a.shape
    colours = np.array([ink.colour(y) for y in range(h)])  # (h, 3)
    if label['key']:
        mask = (mask >= 0.5).astype(float)
    out = a.copy()
    if label['shadow']:
        off = scale
        sh = np.zeros_like(mask)
        sh[off:, off:] = mask[:-off, :-off]
        sh = sh * (1 - mask) * 0.85
        out = out * (1 - sh[..., None]) + ink.shadow * sh[..., None]
    out = out * (1 - mask[..., None]) + colours[:, None, :] * mask[..., None]
    return out


def make(picture, labels, scale, ids_seed):
    """The picture with its labels translated, as an RGB array, and the alpha (key pictures)."""
    a = np.asarray(picture.convert('RGB'), dtype=float)
    h, w, _ = a.shape
    keyc = a[h - 1, 0] if picture.mode == 'P' else a[0, 0]
    border = 4 * scale
    plans = []
    for label in labels:
        box = tuple(v * scale for v in label['box'])
        plans.append((label, box, Ink(a, box, scale, label['ink'])))
    for label, box, ink in plans:
        a = erase(a, box, ink.cover, keyc if label['key'] else None)
    alpha = None
    for label, box, ink in plans:
        if not label['words']:  # only erased
            continue
        x0, y0, x1, y1 = box
        room = (label['w'] or (x1 - x0) // scale - 2) * scale
        mask = words_mask(label, ink, scale, (w, h), room)
        a = draw(a, label, ink, mask, scale)
    if any(label['key'] for label in labels):
        alpha = ~(np.abs(a - keyc).sum(axis=2) < 1)
    return np.clip(np.rint(a), 0, 255).astype(np.uint8), alpha


# The HUD background has the right panel's buttons drawn in it, where
# CControlPanel draws them, with the same pixels as their normal look. The game
# shows the background's copy until a button is drawn again (the mouse over it),
# so the HD and translated backgrounds take the buttons' own pictures instead of
# an upscale or translation of their own (tools/hdui.py does the HD one).
HUD = 'IDB_BACKGROUND'
HUD_BUTTONS = [('IDB_BUT_OPTIONS_NORM', 546, 260), ('IDB_BUT_EQUIP_NORM', 546, 281),
               ('IDB_BUT_STAT_NORM', 546, 302), ('IDB_BUT_SKILLS_NORM', 546, 323),
               ('IDB_BUT_SPELLS_NORM', 546, 344)]


def with_buttons(background, button, scale):
    """The HUD background (RGB array) with button(name), an RGB array, pasted for each button."""
    a = background.copy()
    for name, x, y in HUD_BUTTONS:
        b = button(name)
        a[y * scale:y * scale + b.shape[0], x * scale:x * scale + b.shape[1]] = b
    return a


def rgb(path):
    return np.asarray(Image.open(path).convert('RGB'))


def save_1x(made, original, path):
    path.parent.mkdir(parents=True, exist_ok=True)
    img = Image.fromarray(made)
    if original.mode == 'P':
        # the original palette, but never its transparent index (the first pixel
        # in the file, bottom left) where the original had another one
        pal = original.getpalette()[:768]
        orig_idx = np.asarray(original)
        trans = int(orig_idx[-1, 0])
        colours = np.array(pal, dtype=float).reshape(-1, 3)
        flat = made.reshape(-1, 3).astype(float)
        dist = ((flat[:, None, :] - colours[None, :, :]) ** 2).sum(axis=2)
        dist[:, trans] = np.inf
        idx = dist.argmin(axis=1).reshape(made.shape[:2])
        same = (made == np.asarray(original.convert('RGB'))).all(axis=2)
        idx[same] = orig_idx[same]
        img = Image.fromarray(idx.astype(np.uint8), 'P')
        img.putpalette(pal)
    img.save(path)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('game')
    ap.add_argument('lang')
    ap.add_argument('--sheet')
    ap.add_argument('only', nargs='*')
    args = ap.parse_args()
    game = Path(args.game)
    ids, files = resources()
    sheet = []
    for name, labels in read_spec(args.lang).items():
        if args.only and name not in args.only:
            continue
        if name not in ids or name not in files:
            sys.exit(f'{labels[0]["line"]}: no picture {name}')
        rid = ids[name]
        original = Image.open(files[name])
        made, _ = make(original, labels, 1, rid)
        save_1x(made, original, game / 'Lang' / args.lang / 'res' / f'{rid}.bmp')
        hd_path = game / 'Images' / 'HD' / 'res' / f'{rid}.png'
        if hd_path.exists():
            hd = Image.open(hd_path)
            made_hd, alpha = make(hd, labels, 2, rid)
            dst = game / 'Lang' / args.lang / 'Images' / 'HD' / 'res' / f'{rid}.png'
            dst.parent.mkdir(parents=True, exist_ok=True)
            out = Image.fromarray(made_hd)
            if alpha is not None:
                out = Image.fromarray(np.dstack([made_hd, alpha.astype(np.uint8) * 255]), 'RGBA')
            out.save(dst)
            before, after = hd.convert('RGB'), Image.fromarray(made_hd)
        else:
            before = original.convert('RGB').resize((original.width * 2, original.height * 2), Image.NEAREST)
            after = Image.fromarray(made).resize(before.size, Image.NEAREST)
        print(f'{name} {rid}: {len(labels)} label(s){"" if hd_path.exists() else ", no HD twin"}')
        sheet.append((before, after))
    # the HUD background with the translated buttons
    out = game / 'Lang' / args.lang
    if all((out / 'res' / f'{ids[n]}.bmp').exists() for n, _, _ in HUD_BUTTONS):
        original = Image.open(files[HUD])
        made = with_buttons(np.asarray(original.convert('RGB')), lambda n: rgb(out / 'res' / f'{ids[n]}.bmp'), 1)
        save_1x(made, original, out / 'res' / f'{ids[HUD]}.bmp')
        hd_path = game / 'Images' / 'HD' / 'res' / f'{ids[HUD]}.png'
        if hd_path.exists():
            Image.fromarray(with_buttons(rgb(hd_path), lambda n: rgb(out / 'Images' / 'HD' / 'res' / f'{ids[n]}.png'), 2)
                            ).save(out / 'Images' / 'HD' / 'res' / f'{ids[HUD]}.png')
        print(f'{HUD} {ids[HUD]}: the translated buttons')
    if args.sheet and sheet:
        W = max(b.width for b, _ in sheet)
        H = sum(b.height * 2 + 10 for b, _ in sheet)
        out = Image.new('RGB', (W, H), (255, 0, 255))
        y = 0
        for b, f in sheet:
            out.paste(b, (0, y))
            out.paste(f, (0, y + b.height + 2))
            y += b.height * 2 + 10
        out.save(args.sheet)


if __name__ == '__main__':
    main()
