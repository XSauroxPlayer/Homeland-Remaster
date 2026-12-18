"""Makes the HD (2x) resource pictures the game loads from Images\\HD\\res\\.

    python -I tools/hdui.py <game dir> [--new] [IDB_NAME ...]

For every bitmap resource the interface code uses (the IDB_ names found in
UI_SOURCES), every item's inventory picture (SetImageID on an *Inventory* image
in any source), the map's floors, wall pegs and objects (MAP_SOURCES), or only
the given names, this writes <game dir>\\Images\\HD\\res\\<resource ID>.png:
the bitmap upscaled 2x. Without names it also does the pictures the game loads
from <game dir>\\Images\\*.bmp that are not character sheets (tools/hdsprites.py
does those): talk portraits, book pictures, magic items, equipment screens, into
<game dir>\\Images\\HD\\<name>.png. --new skips the pictures that already exist.

- Real-ESRGAN x4plus, scaled down to 2x, then with the original's colours: the
  difference between the original and the result's 2x2 averages is added back,
  so the picture keeps the model's detail but not its colour shifts. The stone
  frame of the HUD (ANIME) uses realesr-animevideov3, which keeps its texture.
- The game decides transparency from its own pixels (SoftDraw LoadHi), so the
  pictures are opaque. Where a bitmap's transparent colour is a pure one (blue,
  red, magenta...: the colour of the first pixel in the file for 8 bits, of the
  top-left one for 24 bits, as Image::DirectDrawInit picks them), the other
  colours are spread over it first, so the model does not blend it into the
  edges. Item and spell pictures are always drawn with their transparent
  colour, so for them it is spread over whatever the colour is.
- Floor tiles (the 14 pixel high bitmaps of DDObjects.cpp: 45 pixel cells, a
  parallelogram 32 wide) are laid as MapMaster draws them, x = 32 i - 14 j,
  y = 14 j, and the mosaic is upscaled whole: the middle tile, cut out, meets its
  neighbours without seams. Wall pegs (IDB_PEG_*, blocks with a top, a front and
  a right side) the same way along a front wall (x = 32 i, the right neighbour
  covers the side) and a side wall (x = -14 j, y = 14 j, the front neighbour
  covers the front): each pixel comes from the row where it shows.
- The other pictures of the map's objects (MAP_SOURCES: scenery, doors, things
  on the ground) are renders like the characters: realesr-animevideov3, as
  tools/hdsprites.py, always keyed.
- The font (FONT) is a stencil: the letters are its transparent colour on black.
  Its picture is Arial Bold drawn at twice the size, each letter centred on the
  original's ink box and sharing its bottom, black with alpha 0 on the letters
  (SoftDraw then takes transparency from the alpha). No Real-ESRGAN.

Needs Pillow, numpy and ncnn: Real-ESRGAN runs on the CPU through tools/esrgan.py.
Never use realesrgan-ncnn-vulkan: it hangs the graphics card (see esrgan.py).
"""
import re
import sys
from pathlib import Path

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))  # python -I leaves it out
from esrgan import upscale_array
from font import ACCENTS
from langimg import HUD, HUD_BUTTONS, with_buttons

SRC = Path(__file__).resolve().parent.parent / 'src'
UI_SOURCES = ['MainFrm.cpp', 'DirectDraw.cpp', 'MenuFlipWnd.cpp', 'EquipWnd.cpp', 'NewGame.cpp', 'SetupWnd.cpp',
              'DDString.cpp', 'GroupControls.cpp', 'GroupFormation.cpp', 'GroupOrdering.cpp', 'TradeWnd.cpp',
              'StatusWnd.cpp', 'TalkWnd.cpp', 'ControlPanel.cpp', 'Inventory.cpp', 'MessageBox.cpp',
              'CombatButtons.cpp', 'SaveGame.cpp', 'LoadGame.cpp', 'Credits.cpp', 'XferWnd.cpp',
              'ChoosePlayerImage.cpp', 'DDScrollBar.cpp', 'MainFrmControls.cpp', 'PlayerInfo3.cpp', 'Players.cpp']
ANIME = {'IDB_BACKGROUND'}
BRICKS = {'IDB_BRICK_TILE'}  # a map object set up in DDObjects.cpp; x4plus keeps its mortar lines
MAP_SOURCES = ['Scenery.cpp', 'Sign.cpp', 'Useable.cpp', 'LightSource.cpp', 'Container.cpp', 'Traps.cpp',
               'Weapon.cpp', 'Armour.cpp', 'Missile.cpp', 'Potions.cpp', 'FireBomb.cpp', 'Money.cpp', 'Keys.cpp',
               'Bag.cpp', 'Scroll.cpp', 'Walls.cpp', 'Object.cpp']
FLOOR_SOURCE, FLOOR_CELL, FLOOR_H = 'DDObjects.cpp', 45, 14
MOSAIC = 9  # tiles along each direction
FONT = 'IDB_ALPHABET3'
FONT_CELL, FONT_ROW, FONT_LETTER = (13, 16), 48, 2  # CDDString::BuildAlphabet: cell, letters per row, letter colour
FONT_TTF, FONT_SIZE = r'C:\Windows\Fonts\arialbd.ttf', 24

sys.path.insert(0, str(Path(__file__).resolve().parent))
from hdsprites import bleed  # noqa: E402


def resources():
    """IDB name -> (resource ID, bitmap path)."""
    rc = (SRC / 'Homeland.rc').read_bytes().decode('latin-1')
    files = {m[1]: SRC / m[2].replace('\\\\', '/')
             for m in re.finditer(r'^(IDB_\w+)\s+BITMAP\s+(?:\w+\s+)*"([^"]+)"', rc, re.M)}
    ids = {m[1]: int(m[2]) for m in re.finditer(r'^#define\s+(IDB_\w+)\s+(\d+)', (SRC / 'resource.h').read_text('latin-1'), re.M)}
    return {n: (ids[n], f) for n, f in files.items() if n in ids and f.exists()}


def ui_names(res):
    used = set()
    for s in UI_SOURCES:
        used |= set(re.findall(r'\bIDB_\w+', (SRC / s).read_bytes().decode('latin-1')))
    return sorted(used & res.keys())


def names_in(sources, res):
    used = set()
    for s in sources:
        used |= set(re.findall(r'\bIDB_\w+', re.sub(r'//[^\n]*', '', (SRC / s).read_bytes().decode('latin-1'))))
    return used & res.keys()


def floor_names(res):
    return sorted(n for n in names_in([FLOOR_SOURCE], res) if is_floor(res[n][1]))


def peg_names(res):
    return sorted(n for n in names_in(['Walls.cpp'], res) if n.startswith('IDB_PEG_'))


def item_names(res):
    used = set()
    for p in SRC.glob('*.cpp'):
        used |= set(re.findall(r'\w*Inventory\w*(?:\[[^\]]*\])?\s*(?:\.|->)\s*SetImageID\(\s*(IDB_\w+)',
                               p.read_bytes().decode('latin-1')))
    for p in SRC.glob('Spells*.cpp'):
        used |= set(re.findall(r'\bIDB_SPELL_\w+', p.read_bytes().decode('latin-1')))
    return sorted(used & res.keys())


def file_names(game):
    """The game's Images\\*.bmp that are not character sheets."""
    from hdsprites import sheet_names
    sheets = {n.lower() for n in sheet_names(game / 'Images')}
    return sorted(p.name for p in (game / 'Images').glob('*.bmp') if p.name.lower() not in sheets)


def load(path, keyed=False):
    """The bitmap as RGB, and the mask of its pixels that are not its transparent
    colour, if that is a pure one or the bitmap is keyed."""
    im = Image.open(path)
    rgb = np.array(im.convert('RGB'))
    key = rgb[-1, 0] if im.mode == 'P' else rgb[0, 0]
    pure = all(c in (0, 255) for c in key) and 0 < int(key.sum()) < 765
    return rgb, ~(rgb == key).all(2) if pure or keyed else np.ones(rgb.shape[:2], bool)


def font(path):
    """The font picture: RGBA, 2x, black, alpha 0 on the letters."""
    from PIL import ImageDraw, ImageFont
    lo = np.array(Image.open(path)) == FONT_LETTER
    (cw, ch), ttf = FONT_CELL, ImageFont.truetype(FONT_TTF, FONT_SIZE)
    ink = np.zeros((2 * lo.shape[0], 2 * lo.shape[1]), bool)
    # from '!'; the 2nd row has one letter less; the 3rd has the accented letters
    letters = [(i, chr(32 + i)) for i in range(1, 2 * FONT_ROW - 1)]
    letters += [(2 * FONT_ROW + k, a) for k, a in enumerate(ACCENTS)]
    for i, letter in letters:
        r, c = divmod(i, FONT_ROW)
        ys, xs = np.nonzero(lo[r * ch:(r + 1) * ch, c * cw:(c + 1) * cw])
        if len(xs) == 0:
            continue
        im = Image.new('L', (4 * cw, 4 * ch))
        ImageDraw.Draw(im).text((cw, ch), letter, font=ttf, fill=255)
        g = np.array(im) > 110
        gy, gx = np.nonzero(g)
        g = g[gy.min():gy.max() + 1, gx.min():gx.max() + 1]
        h, w = g.shape
        x0 = min(max((2 * xs.min() + 2 * xs.max() + 2 - w) // 2, 0), 2 * cw - w)
        y0 = max(2 * ys.max() + 2 - h, 0)
        g = g[:2 * ch - y0]
        ink[2 * r * ch + y0:2 * r * ch + y0 + g.shape[0], 2 * c * cw + x0:2 * c * cw + x0 + w] |= g
    rgba = np.zeros(ink.shape + (4,), np.uint8)
    rgba[..., 3] = np.where(ink, 0, 255)
    return rgba


def lay(tile, mask, steps, n=MOSAIC):
    """The tile drawn n times along each step (dx, dy), later ones over earlier
    ones, on a canvas with room around: the canvas (colours spread over the
    empty part), the index of the tile shown at each pixel (-1: none), the
    middle tile's index and position."""
    h, w = mask.shape
    pos = [(sum(k * s[0] for k, s in zip(ks, steps)), sum(k * s[1] for k, s in zip(ks, steps)))
           for ks in np.ndindex(*(n,) * len(steps))]
    x0, y0 = min(p[0] for p in pos), min(p[1] for p in pos)
    pos = [(x - x0, y - y0) for x, y in pos]
    W, H = max(p[0] for p in pos) + w, max(p[1] for p in pos) + h
    canvas, owner = np.zeros((H, W, 3), np.uint8), np.full((H, W), -1)
    for k, (x, y) in enumerate(pos):
        canvas[y:y + h, x:x + w][mask] = tile[mask]
        owner[y:y + h, x:x + w][mask] = k
    mid = np.ravel_multi_index((n // 2,) * len(steps), (n,) * len(steps))
    have = owner >= 0
    return (bleed(canvas, have) if not have.all() else canvas), owner, mid, pos[mid]


def tile_hd(tile, mask, steps):
    """The tile upscaled inside its mosaic, and where it shows there (2x)."""
    canvas, owner, mid, (x, y) = lay(tile, mask, steps)
    h, w = mask.shape
    hd = x4plus(canvas)[2 * y:2 * (y + h), 2 * x:2 * (x + w)]
    shown = np.repeat(np.repeat(owner[y:y + h, x:x + w] == mid, 2, 0), 2, 1)
    return hd, shown


def is_floor(path):
    return Image.open(path).height == FLOOR_H


def floor(path):
    """Each 45 pixel cell from its mosaic; the transparent colour is the top-left pixel."""
    idx, rgb = np.array(Image.open(path)), np.array(Image.open(path).convert('RGB'))
    hd = x4plus(bleed(rgb, idx != idx[0, 0]))  # columns past the last cell
    for c in range(rgb.shape[1] // FLOOR_CELL):
        cell = np.s_[:, c * FLOOR_CELL:(c + 1) * FLOOR_CELL]
        hd[:, 2 * c * FLOOR_CELL:2 * (c + 1) * FLOOR_CELL] = \
            tile_hd(rgb[cell], idx[cell] != idx[0, 0], [(32, 0), (-14, 14)])[0]
    return hd


def peg(path):
    rgb, mask = load(path, True)
    front, shown = tile_hd(rgb, mask, [(32, 0)])
    side, _ = tile_hd(rgb, mask, [(-14, 14)])
    return np.where(shown[..., None], front, side)


def x4plus(rgb):
    """Real-ESRGAN x4plus scaled down to 2x, with the original's colours."""
    h, w = rgb.shape[:2]
    big = Image.fromarray(upscale_array('realesrgan-x4plus', 4, rgb))
    return colour_fix(rgb, np.array(big.resize((w * 2, h * 2), Image.LANCZOS)))


def anime(rgb):
    return upscale_array('realesr-animevideov3', 2, rgb)


def colour_fix(orig, hd):
    """hd plus the difference between orig and hd's 2x2 averages, spread bilinearly."""
    o = orig.astype(np.float32)
    a = hd.astype(np.float32)
    h, w = o.shape[:2]
    down = a.reshape(h, 2, w, 2, 3).mean((1, 3))
    delta = Image.fromarray(((o - down) / 2 + 128).clip(0, 255).astype(np.uint8))
    up = (np.asarray(delta.resize((w * 2, h * 2), Image.BILINEAR), np.float32) - 128) * 2
    return (a + up).clip(0, 255).astype(np.uint8)


def main():
    args = sys.argv[1:]
    new = '--new' in args
    args = [a for a in args if a != '--new']
    game = Path(args[0])
    res = resources()
    ui, items = set(ui_names(res)), set(item_names(res))
    floors, pegs = set(floor_names(res)), set(peg_names(res))
    objects = (names_in(MAP_SOURCES, res) | BRICKS) - ui - items - floors - pegs
    names = args[1:] or sorted(ui | items | floors | pegs | objects)
    out = game / 'Images' / 'HD' / 'res'
    out.mkdir(parents=True, exist_ok=True)
    made = 0
    for n in names:
        dst = out / f'{res[n][0]}.png'
        if new and dst.exists():
            continue
        if n == FONT:
            Image.fromarray(font(res[n][1])).save(dst, optimize=True)
            continue
        if n in floors:
            hd = floor(res[n][1])
        elif n in pegs:
            hd = peg(res[n][1])
        else:
            rgb, mask = load(res[n][1], n in items or n in objects)
            o = bleed(rgb, mask) if not mask.all() else rgb
            hd = anime(o) if n in ANIME or (n in objects and n not in BRICKS) else x4plus(o)
        w, h = Image.open(res[n][1]).size
        assert hd.shape[:2] == (h * 2, w * 2), n
        Image.fromarray(hd).save(dst, optimize=True)
        made += 1
        print(n, dst.name, flush=True)
    if HUD in names or any(n in names for n, _, _ in HUD_BUTTONS):  # tools/langimg.py: with_buttons
        hud = out / f'{res[HUD][0]}.png'
        rgb = lambda n: np.asarray(Image.open(out / f'{res[n][0]}.png').convert('RGB'))
        Image.fromarray(with_buttons(rgb(HUD), rgb, 2)).save(hud, optimize=True)
        print(HUD, hud.name, 'with the buttons', flush=True)
    for n in [] if args[1:] else file_names(game):
        src, dst = game / 'Images' / n, out.parent / (Path(n).stem + '.png')
        if new and dst.exists():
            continue
        if is_floor(src):
            hd = floor(src)
        else:
            rgb, mask = load(src)
            hd = x4plus(bleed(rgb, mask) if not mask.all() else rgb)
        Image.fromarray(hd).save(dst, optimize=True)
        made += 1
        print(n, dst.name, flush=True)
    print(made, 'pictures ->', out.parent)


if __name__ == '__main__':
    main()
