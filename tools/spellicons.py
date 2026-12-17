r"""Icons of the spells the remaster wrote (src/SpellsRemaster.cpp), drawn from the original ones.

    python -I tools/spellicons.py [--sheet out.png]

Each icon is painted at four times the size from pieces of the game's own spell icons
(src/res), recoloured, then brought down to the game's 36x33 and written as a 24-bit
bitmap into src/res, named in Homeland.rc. The HD twins come from tools/hdui.py like
every other picture.
"""
import argparse
import math
from pathlib import Path

from PIL import Image, ImageChops, ImageDraw, ImageEnhance, ImageFilter, ImageOps

RES = Path(__file__).resolve().parent.parent / 'src' / 'res'
W, H, S = 36, 33, 4  # the game's icon size, drawing scale
BLUE = (0, 0, 255)  # the background of most original icons


def src(name, key=None):
    """An original icon at drawing scale, RGBA; key: background colour made transparent."""
    im = Image.open(RES / name).convert('RGB')
    if im.size != (W, H):
        im = im.resize((W, H), Image.NEAREST)
    im = im.resize((W * S, H * S), Image.NEAREST).convert('RGBA')
    if key is not None:
        px = im.load()
        for y in range(im.height):
            for x in range(im.width):
                r, g, b, _ = px[x, y]
                if abs(r - key[0]) + abs(g - key[1]) + abs(b - key[2]) < 60:
                    px[x, y] = (0, 0, 0, 0)
    return im


def bg(colour, colour2=None):
    """A background, flat or a vertical gradient."""
    im = Image.new('RGBA', (W * S, H * S), colour + (255,))
    if colour2:
        d = ImageDraw.Draw(im)
        for y in range(H * S):
            t = y / (H * S - 1)
            d.line([(0, y), (W * S, y)], fill=tuple(int(a + (b - a) * t) for a, b in zip(colour, colour2)) + (255,))
    return im


def tint(im, colour, amount=1.0):
    """Recolours keeping the light and dark of the picture."""
    alpha = im.getchannel('A')
    grey = ImageOps.grayscale(im.convert('RGB'))
    col = ImageOps.colorize(grey, (0, 0, 0), colour, mid=tuple(c // 2 for c in colour)).convert('RGBA')
    out = Image.blend(im.convert('RGBA'), col, amount)
    out.putalpha(alpha)
    return out


def glow(im, colour, radius=10, strength=2.0):
    """A soft halo of colour around the shape of im."""
    a = im.getchannel('A').filter(ImageFilter.GaussianBlur(radius))
    a = a.point(lambda v: min(255, int(v * strength)))
    halo = Image.new('RGBA', im.size, colour + (0,))
    halo.putalpha(a)
    return halo


def rays(size, colour, n=12, inner=0.15, outer=0.5, width=5, centre=None):
    im = Image.new('RGBA', size, (0, 0, 0, 0))
    d = ImageDraw.Draw(im)
    cx, cy = centre or (size[0] / 2, size[1] / 2)
    r = min(size) * outer
    for i in range(n):
        a = 2 * math.pi * i / n
        rr = r * (1.0 if i % 2 == 0 else 0.65)
        d.line([(cx + math.cos(a) * r * inner, cy + math.sin(a) * r * inner),
                (cx + math.cos(a) * rr, cy + math.sin(a) * rr)], fill=colour + (255,), width=width)
    return im.filter(ImageFilter.GaussianBlur(1.5))


def over(base, *layers, at=(0, 0)):
    out = base.copy()
    for layer in layers:
        out.alpha_composite(layer, at)
    return out


def scaled(im, f, centre=True):
    """im scaled by f on a canvas of the icon's size."""
    small = im.resize((int(im.width * f), int(im.height * f)), Image.LANCZOS)
    out = Image.new('RGBA', (W * S, H * S), (0, 0, 0, 0))
    out.alpha_composite(small, ((out.width - small.width) // 2, (out.height - small.height) // 2) if centre else (0, 0))
    return out


def drop(d, cx, cy, r, colour):
    """A water drop: a circle under a point."""
    d.ellipse([cx - r, cy - r, cx + r, cy + r], fill=colour)
    d.polygon([(cx - r * 0.95, cy - r * 0.3), (cx, cy - r * 2.4), (cx + r * 0.95, cy - r * 0.3)], fill=colour)
    d.ellipse([cx - r * 0.5, cy - r * 0.4, cx - r * 0.1, cy + r * 0.2], fill=(220, 240, 255, 255))


def sword(size, blade=(200, 205, 215), hilt=(120, 80, 40)):
    im = Image.new('RGBA', size, (0, 0, 0, 0))
    d = ImageDraw.Draw(im)
    w, h = size
    # blade from bottom left to top right
    d.polygon([(w * 0.22, h * 0.70), (w * 0.30, h * 0.78), (w * 0.84, h * 0.20), (w * 0.86, h * 0.12), (w * 0.78, h * 0.14)],
              fill=blade + (255,), outline=(60, 60, 70, 255))
    d.line([(w * 0.12, h * 0.60), (w * 0.38, h * 0.88)], fill=(180, 150, 60, 255), width=9)  # guard
    d.line([(w * 0.10, h * 0.90), (w * 0.24, h * 0.75)], fill=hilt + (255,), width=10)  # grip
    return im


def shield(size, colour, rim=(230, 230, 240)):
    im = Image.new('RGBA', size, (0, 0, 0, 0))
    d = ImageDraw.Draw(im)
    w, h = size
    pts = [(w * 0.2, h * 0.12), (w * 0.8, h * 0.12), (w * 0.8, h * 0.5), (w * 0.5, h * 0.92), (w * 0.2, h * 0.5)]
    d.polygon(pts, fill=rim + (255,))
    inner = [(w * 0.27, h * 0.18), (w * 0.73, h * 0.18), (w * 0.73, h * 0.48), (w * 0.5, h * 0.83), (w * 0.27, h * 0.48)]
    d.polygon(inner, fill=colour + (255,))
    return im


def snowflake(size, colour, centre, r, width=5):
    im = Image.new('RGBA', size, (0, 0, 0, 0))
    d = ImageDraw.Draw(im)
    cx, cy = centre
    for i in range(6):
        a = math.pi * i / 3
        x, y = cx + math.cos(a) * r, cy + math.sin(a) * r
        d.line([(cx, cy), (x, y)], fill=colour + (255,), width=width)
        for s in (-1, 1):
            b = a + s * 0.6
            mx, my = cx + math.cos(a) * r * 0.6, cy + math.sin(a) * r * 0.6
            d.line([(mx, my), (mx + math.cos(b) * r * 0.3, my + math.sin(b) * r * 0.3)], fill=colour + (255,), width=width - 1)
    return im


def crack(size, colour=(30, 20, 10), seed=3):
    import random
    rnd = random.Random(seed)
    im = Image.new('RGBA', size, (0, 0, 0, 0))
    d = ImageDraw.Draw(im)
    w, h = size
    x, y = w * 0.5, 0
    pts = [(x, y)]
    while y < h:
        y += h / 7
        x += rnd.uniform(-w * 0.15, w * 0.15)
        pts.append((x, y))
    d.line(pts, fill=colour + (255,), width=9)
    for i in (2, 4):
        px_, py_ = pts[i]
        d.line([(px_, py_), (px_ + rnd.choice((-1, 1)) * w * 0.25, py_ + h * 0.12)], fill=colour + (255,), width=6)
    return im


def circle_arrow(size, colour, width=10):
    im = Image.new('RGBA', size, (0, 0, 0, 0))
    d = ImageDraw.Draw(im)
    w, h = size
    box = [w * 0.2, h * 0.18, w * 0.8, h * 0.82]
    d.arc(box, 40, 330, fill=colour + (255,), width=width)
    # arrow head at 40 degrees
    a = math.radians(40)
    cx, cy, rx, ry = w * 0.5, h * 0.5, w * 0.3, h * 0.32
    tx, ty = cx + math.cos(a) * rx, cy + math.sin(a) * ry
    d.polygon([(tx - 16, ty - 2), (tx + 16, ty - 6), (tx + 2, ty + 18)], fill=colour + (255,))
    return im


def plus(size, colour, rim=(255, 255, 255), f=1.0):
    """A cross like the Heal icon's, in any colour."""
    im = Image.new('RGBA', size, (0, 0, 0, 0))
    d = ImageDraw.Draw(im)
    w, h = size
    a, b = 0.36 + (1 - f) * 0.1, 0.64 - (1 - f) * 0.1
    c, e = 0.12 + (1 - f) * 0.2, 0.88 - (1 - f) * 0.2
    for box, col in (((-6, 6), rim), ((0, 0), colour)):
        g = box[1]
        d.rectangle([w * a - g, h * c - g, w * b + g, h * e + g], fill=col + (255,))
        d.rectangle([w * c - g, h * a - g, w * e + g, h * b + g], fill=col + (255,))
    return im


def figure(name='Stoneskin.BMP'):
    """The walking man of Stoneskin/Toughskin on its own."""
    return src(name, key=(16, 8, 200))


def make():
    size = (W * S, H * S)
    eye = src('Blink.bmp')
    sun = src('Sunlight.bmp')
    fire = src('spell_fi.bmp', key=BLUE)
    flame = src('spell_fl.bmp', key=BLUE)
    burst = src('LightningSheet.bmp', key=BLUE)
    confused = src('Confused.bmp')
    familiar = src('Familiar.bmp')
    shock = src('spell_sh.bmp', key=BLUE)
    nosign = src('spell_cu.bmp', key=BLUE)
    man = figure()
    icons = {}

    # fire
    icons['SpellDazzle.bmp'] = over(eye, rays(size, (255, 250, 180), 12, 0.25, 0.55, 6))
    icons['SpellMajorDazzle.bmp'] = over(tint(eye, (255, 220, 120), 0.4), rays(size, (255, 255, 220), 16, 0.1, 0.75, 7),
                                         rays(size, (255, 200, 60), 8, 0.3, 0.9, 4))
    blade = sword(size)
    icons['SpellFlameWeapon.bmp'] = over(bg((90, 10, 0), (20, 0, 0)), glow(blade, (255, 120, 0), 8, 3), blade,
                                         scaled(flame.rotate(-40, expand=False), 1.0))
    aura = Image.new('RGBA', size, (0, 0, 0, 0))
    da = ImageDraw.Draw(aura)
    for k, col in enumerate(((255, 60, 60), (255, 200, 40), (80, 255, 80), (60, 160, 255), (200, 80, 255))):
        r = 62 - k * 9
        da.ellipse([W * S / 2 - r, H * S / 2 - r * 0.62, W * S / 2 + r, H * S / 2 + r * 0.62], outline=col + (255,), width=5)
    icons['SpellAurasight.bmp'] = over(tint(eye, (255, 200, 120), 0.3), aura.filter(ImageFilter.GaussianBlur(1.2)))
    # Mind Sense: an original spell whose picture the game never had (IDB_SPELL_MINDSENSE)
    waves = Image.new('RGBA', size, (0, 0, 0, 0))
    dw = ImageDraw.Draw(waves)
    for k in range(3):
        r = 30 + k * 18
        for sx in (-1, 1):
            box = [W * S / 2 - r, H * S / 2 - r, W * S / 2 + r, H * S / 2 + r]
            dw.arc(box, 180 - 35 if sx < 0 else -35, 180 + 35 if sx < 0 else 35, fill=(230, 170, 255, 255), width=5)
    oval = tint(eye, (190, 120, 255), 0.55).copy()
    mask = Image.new('L', size, 0)
    ImageDraw.Draw(mask).ellipse([W * S * 0.18, H * S * 0.22, W * S * 0.82, H * S * 0.78], fill=255)
    oval.putalpha(ImageChops.multiply(oval.getchannel('A'), mask.filter(ImageFilter.GaussianBlur(6))))
    icons['SpellMindSense.bmp'] = over(bg((40, 0, 70), (10, 0, 25)), scaled(oval, 0.8),
                                       glow(waves, (200, 120, 255), 8, 2), waves)
    icons['SpellIncinerate.bmp'] = over(bg((60, 0, 0), (10, 0, 0)), glow(scaled(fire, 1.5), (255, 80, 0), 14, 2.5),
                                        scaled(tint(fire, (255, 230, 120), 0.5), 1.5))
    icons['SpellFireAura.bmp'] = over(bg((40, 10, 0)), glow(man, (255, 110, 0), 12, 3.5), tint(man, (255, 190, 120), 0.8))
    icons['SpellImmolation.bmp'] = over(bg((90, 0, 0), (20, 0, 0)), tint(burst, (255, 140, 20), 1.0),
                                        glow(burst, (255, 60, 0), 6, 1.5))
    demon = tint(figure('Toughskin.bmp'), (230, 40, 20), 0.85)
    horns = Image.new('RGBA', size, (0, 0, 0, 0))
    dh = ImageDraw.Draw(horns)
    bb = demon.getchannel('A').getbbox() or (0, 0, W * S, H * S)
    hx, hy = (bb[0] + bb[2]) / 2, bb[1]
    dh.polygon([(hx - 12, hy + 10), (hx - 20, hy - 8), (hx - 4, hy + 6)], fill=(240, 230, 200, 255))
    dh.polygon([(hx + 12, hy + 10), (hx + 20, hy - 8), (hx + 4, hy + 6)], fill=(240, 230, 200, 255))
    icons['SpellInvokeDaemon.bmp'] = over(bg((30, 0, 0), (0, 0, 0)), glow(demon, (255, 40, 0), 10, 2.5), demon, horns)

    # water
    icons['SpellAlertness.bmp'] = over(tint(eye, (120, 200, 255), 0.35), rays(size, (200, 240, 255), 8, 0.62, 0.8, 4))
    water = bg((150, 210, 255), (60, 120, 220))
    dd = ImageDraw.Draw(water)
    drop(dd, W * S * 0.35, H * S * 0.62, 26, (20, 80, 220, 255))
    drop(dd, W * S * 0.7, H * S * 0.48, 18, (40, 110, 240, 255))
    icons['SpellDispelThirst.bmp'] = water
    green = plus(size, (40, 200, 80))
    icons['SpellRegeneration.bmp'] = over(bg((0, 40, 120), (0, 10, 60)), glow(green, (80, 255, 120), 10, 2), green)
    icons['SpellClarity.bmp'] = over(tint(confused, (140, 200, 255), 0.45), glow(rays(size, (255, 255, 255), 10, 0.05, 0.35, 4), (200, 240, 255), 4, 1.5))
    mind = shield(size, (110, 60, 200))
    icons['SpellMindShield.bmp'] = over(bg((20, 10, 60)), glow(mind, (180, 140, 255), 8, 2), mind,
                                        scaled(tint(eye, (220, 200, 255), 0.3), 0.32))
    ice = shield(size, (40, 120, 220), rim=(220, 240, 255))
    icons['SpellProtectCold.bmp'] = over(bg((0, 0, 255)), ice, snowflake(size, (240, 250, 255), (W * S * 0.5, H * S * 0.45), 28))
    waves = Image.new('RGBA', size, (0, 0, 0, 0))
    dw = ImageDraw.Draw(waves)
    for k in range(3):
        y0 = H * S * (0.55 + 0.13 * k)
        dw.line([(x, y0 + 6 * math.sin(x / 10)) for x in range(0, W * S, 4)], fill=(120, 200, 255, 255), width=6)
    icons['SpellQuenchFire.bmp'] = over(bg((0, 0, 255)), scaled(tint(fire, (180, 180, 180), 0.6), 1.2), waves)

    # air
    dome = Image.new('RGBA', size, (0, 0, 0, 0))
    ImageDraw.Draw(dome).pieslice([W * S * 0.05, H * S * 0.1, W * S * 0.95, H * S * 1.7], 180, 360,
                                  fill=(160, 220, 255, 90), outline=(230, 250, 255, 255), width=6)
    icons['SpellShelter.bmp'] = over(familiar, dome)
    sparks = rays(size, (220, 160, 255), 10, 0.05, 0.42, 5)
    icons['SpellDispel.bmp'] = over(bg((20, 0, 90)), glow(sparks, (200, 120, 255), 8, 2), sparks, nosign)
    icons['SpellSummonAnimals.bmp'] = over(tint(familiar, (120, 200, 90), 0.35), rays(size, (255, 255, 160), 8, 0.7, 0.85, 3))
    barrier = shield(size, (200, 200, 255), rim=(255, 255, 255))
    icons['SpellForceBarrier.bmp'] = over(bg((40, 0, 90), (0, 0, 40)), glow(barrier, (220, 180, 255), 12, 3),
                                          tint(barrier, (210, 190, 255), 0.6))
    storm = bg((70, 70, 90), (20, 20, 40))
    ds = ImageDraw.Draw(storm)
    for cx_, cy_, r in ((40, 30, 26), (75, 24, 30), (110, 34, 24), (60, 44, 24), (95, 46, 22)):
        ds.ellipse([cx_ - r, cy_ - r * 0.7, cx_ + r, cy_ + r * 0.7], fill=(150, 150, 170, 255))
    bolt = [(78, 48), (60, 84), (76, 84), (56, 128), (98, 74), (80, 74), (96, 48)]
    ds.polygon(bolt, fill=(255, 255, 160, 255))
    icons['SpellStorm.bmp'] = storm
    icons['SpellRecall.bmp'] = over(bg((0, 0, 255)), glow(circle_arrow(size, (255, 240, 80)), (255, 255, 200), 6, 2),
                                    circle_arrow(size, (255, 240, 80)), scaled(tint(man, (255, 255, 255), 0.3), 0.45))
    icons['SpellForceBlast.bmp'] = over(bg((10, 10, 70)), glow(shock, (180, 230, 255), 8, 2.5), tint(shock, (230, 245, 255), 0.8))

    # earth
    half = man.copy()
    a = half.getchannel('A').point(lambda v: v // 3)
    half.putalpha(a)
    solid = man.crop((0, H * S // 2, W * S, H * S))
    mat = over(bg((16, 8, 200)), half)
    mat.alpha_composite(solid, (0, H * S // 2))
    icons['SpellMaterialize.bmp'] = mat
    ghost = tint(man, (160, 255, 255), 0.7).filter(ImageFilter.GaussianBlur(3))
    ghost.putalpha(ghost.getchannel('A').point(lambda v: v * 2 // 3))
    icons['SpellEtherealize.bmp'] = over(bg((16, 8, 200)), glow(man, (120, 255, 255), 10, 1.5), ghost)
    gold = plus(size, (240, 190, 40), rim=(255, 250, 220))
    icons['SpellRevive.bmp'] = over(bg((0, 0, 90), (0, 0, 30)), glow(gold, (255, 230, 120), 14, 2.5), gold)
    icons['SpellDepetrify.bmp'] = over(tint(src('Stoneskin.BMP'), (150, 150, 150), 0.3),
                                       scaled(plus(size, (40, 200, 80)), 0.5))
    ground = bg((150, 110, 60), (90, 60, 30))
    dg = ImageDraw.Draw(ground)
    for x0, y0, r in ((24, 110, 12), (112, 100, 14), (40, 30, 9), (120, 30, 8)):
        dg.ellipse([x0 - r, y0 - r * 0.7, x0 + r, y0 + r * 0.7], fill=(110, 100, 90, 255), outline=(50, 40, 30, 255), width=3)
    icons['SpellEarthquake.bmp'] = over(ground, crack(size))
    return icons


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--sheet')
    args = ap.parse_args()
    icons = make()
    sheet = Image.new('RGB', (len(icons) * (W * 4 + 8), H * 4), (255, 0, 255))
    for i, (name, im) in enumerate(icons.items()):
        out = Image.new('RGB', im.size, (0, 0, 0))
        out.paste(im, mask=im.getchannel('A'))
        small = out.resize((W, H), Image.LANCZOS)
        small = ImageEnhance.Sharpness(small).enhance(1.4)
        small.save(RES / name)
        sheet.paste(small.resize((W * 4, H * 4), Image.NEAREST), (i * (W * 4 + 8), 0))
        print(name)
    if args.sheet:
        sheet.save(args.sheet)


if __name__ == '__main__':
    main()
