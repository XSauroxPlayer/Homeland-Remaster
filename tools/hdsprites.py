"""Makes the HD (2x) character sprites the game loads from Images\\HD\\.

    python -I tools/hdsprites.py <game dir> [name ...]

For every sheet named in <game dir>\\Images\\PlayerImages.dat (or only the given
names) this writes <game dir>\\Images\\HD\\<name>.png: the sheet upscaled 2x
by Real-ESRGAN realesr-animevideov3, RGBA, alpha 0 where the game draws nothing.

- The transparent colour is the palette index of the first pixel in the file
  (bottom-left, as CDIBitmap::SetTransColorIndex picks it).
- Before upscaling, sprite colours are spread a few pixels into the background
  so the model does not blend the background colour into the outlines.
- The HD outline stays inside the 2x original one (the game keys transparency on
  the original pixels) and rounds its corners: alpha = nearest-2x mask AND the
  bilinear-2x mask >= 0.5.

Needs Pillow, numpy and realesrgan-ncnn-vulkan (REALESRGAN env var, default
D:\\Programmi\\realesrgan\\realesrgan-ncnn-vulkan.exe).
"""
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

import numpy as np
from PIL import Image

ESRGAN = os.environ.get('REALESRGAN', r'D:\Programmi\realesrgan\realesrgan-ncnn-vulkan.exe')
BLEED = 4  # pixels of colour spread into the background


def sheet_names(images):
    text = (images / 'PlayerImages.dat').read_bytes().decode('latin-1')
    present = {p.name.lower(): p.name for p in images.iterdir()}
    return sorted({present[n.lower()] for n in re.findall(r'\w+\.bmp', text, re.I) if n.lower() in present})


def load(path):
    im = Image.open(path)
    assert im.mode == 'P', f'{path}: not 8-bit'
    idx = np.array(im)
    key = idx[-1, 0]  # first pixel of the bottom-up file
    rgb = np.array(im.convert('RGB'))
    return rgb, idx != key


def bleed(rgb, mask):
    """Spreads opaque colours outwards BLEED pixels (average of the opaque neighbours)."""
    rgb = rgb.astype(np.float32)
    have = mask.copy()
    for _ in range(BLEED):
        acc = np.zeros_like(rgb)
        cnt = np.zeros(have.shape, np.float32)
        for dy, dx in ((-1, 0), (1, 0), (0, -1), (0, 1), (-1, -1), (-1, 1), (1, -1), (1, 1)):
            h = np.roll(have, (dy, dx), (0, 1))
            acc += np.roll(rgb, (dy, dx), (0, 1)) * h[..., None]
            cnt += h
        grow = ~have & (cnt > 0)
        rgb[grow] = acc[grow] / cnt[grow][:, None]
        have |= grow
    return rgb.clip(0, 255).astype(np.uint8)


def hd_alpha(mask):
    near = mask.repeat(2, 0).repeat(2, 1)
    h, w = mask.shape
    soft = np.array(Image.fromarray(mask.astype(np.uint8) * 255).resize((w * 2, h * 2), Image.BILINEAR))
    return near & (soft >= 128)


def main():
    game = Path(sys.argv[1])
    images = game / 'Images'
    names = sys.argv[2:] or sheet_names(images)
    out = images / 'HD'
    out.mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory() as tmp:
        src, up = Path(tmp) / 'in', Path(tmp) / 'out'
        src.mkdir(), up.mkdir()
        masks = {}
        for n in names:
            rgb, mask = load(images / n)
            masks[n] = mask
            Image.fromarray(bleed(rgb, mask)).save(src / (Path(n).stem + '.png'))
        subprocess.run([ESRGAN, '-i', str(src), '-o', str(up), '-n', 'realesr-animevideov3',
                        '-s', '2', '-f', 'png'], check=True, capture_output=True)
        for n in names:
            stem = Path(n).stem
            hd = np.array(Image.open(up / (stem + '.png')).convert('RGB'))
            alpha = hd_alpha(masks[n])
            assert hd.shape[:2] == alpha.shape, n
            rgba = np.dstack([hd, alpha.astype(np.uint8) * 255])
            rgba[~alpha, :3] = 0
            Image.fromarray(rgba, 'RGBA').save(out / (stem + '.png'), optimize=True)
    print(len(names), 'sheets ->', out)


if __name__ == '__main__':
    main()
