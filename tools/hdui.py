"""Makes the HD (2x) interface pictures the game loads from Images\\HD\\res\\.

    python -I tools/hdui.py <game dir> [IDB_NAME ...]

For every bitmap resource the interface code uses (the IDB_ names found in
UI_SOURCES, or only the given names) this writes
<game dir>\\Images\\HD\\res\\<resource ID>.png: the bitmap upscaled 2x.

- Real-ESRGAN x4plus, scaled down to 2x, then with the original's colours: the
  difference between the original and the result's 2x2 averages is added back,
  so the picture keeps the model's detail but not its colour shifts. The stone
  frame of the HUD (ANIME) uses realesr-animevideov3, which keeps its texture.
- The game decides transparency from its own pixels (SoftDraw LoadHi), so the
  pictures are opaque. Where a bitmap's transparent colour is a pure one (blue,
  red, magenta...: the colour of the first pixel in the file for 8 bits, of the
  top-left one for 24 bits, as Image::DirectDrawInit picks them), the other
  colours are spread over it first, so the model does not blend it into the
  edges.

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
SRC = Path(__file__).resolve().parent.parent / 'src'
UI_SOURCES = ['MainFrm.cpp', 'DirectDraw.cpp', 'MenuFlipWnd.cpp', 'EquipWnd.cpp', 'NewGame.cpp', 'SetupWnd.cpp',
              'DDString.cpp', 'GroupControls.cpp', 'GroupFormation.cpp', 'GroupOrdering.cpp', 'TradeWnd.cpp',
              'StatusWnd.cpp', 'TalkWnd.cpp', 'ControlPanel.cpp', 'Inventory.cpp', 'MessageBox.cpp',
              'CombatButtons.cpp', 'SaveGame.cpp', 'LoadGame.cpp', 'Credits.cpp', 'XferWnd.cpp',
              'ChoosePlayerImage.cpp', 'DDScrollBar.cpp', 'MainFrmControls.cpp']
ANIME = {'IDB_BACKGROUND'}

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


def load(path):
    """The bitmap as RGB, and the mask of its pixels that are not a pure transparent colour."""
    im = Image.open(path)
    rgb = np.array(im.convert('RGB'))
    key = rgb[-1, 0] if im.mode == 'P' else rgb[0, 0]
    pure = all(c in (0, 255) for c in key) and 0 < int(key.sum()) < 765
    return rgb, ~(rgb == key).all(2) if pure else np.ones(rgb.shape[:2], bool)


def colour_fix(orig, hd):
    """hd plus the difference between orig and hd's 2x2 averages, spread bilinearly."""
    o = orig.astype(np.float32)
    a = hd.astype(np.float32)
    h, w = o.shape[:2]
    down = a.reshape(h, 2, w, 2, 3).mean((1, 3))
    delta = Image.fromarray(((o - down) / 2 + 128).clip(0, 255).astype(np.uint8))
    up = (np.asarray(delta.resize((w * 2, h * 2), Image.BILINEAR), np.float32) - 128) * 2
    return (a + up).clip(0, 255).astype(np.uint8)


def upscale(model, scale, src, dst):
    """One process per picture: given many, realesrgan-ncnn-vulkan turns some of them into noise."""
    subprocess.run([ESRGAN, '-i', str(src), '-o', str(dst), '-n', model, '-s', str(scale), '-f', 'png'],
                   check=True, capture_output=True)


def main():
    game = Path(sys.argv[1])
    res = resources()
    names = sys.argv[2:] or ui_names(res)
    out = game / 'Images' / 'HD' / 'res'
    out.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        for n in names:
            rgb, mask = load(res[n][1])
            o = bleed(rgb, mask) if not mask.all() else rgb
            h, w = o.shape[:2]
            Image.fromarray(o).save(tmp / 'in.png')
            if n in ANIME:
                upscale('realesr-animevideov3', 2, tmp / 'in.png', tmp / 'out.png')
                hd = np.array(Image.open(tmp / 'out.png').convert('RGB'))
            else:
                upscale('realesrgan-x4plus', 4, tmp / 'in.png', tmp / 'out.png')
                big = Image.open(tmp / 'out.png').convert('RGB')
                hd = colour_fix(o, np.array(big.resize((w * 2, h * 2), Image.LANCZOS)))
            assert hd.shape[:2] == (h * 2, w * 2), n
            Image.fromarray(hd).save(out / f'{res[n][0]}.png', optimize=True)
    print(len(names), 'bitmaps ->', out)


if __name__ == '__main__':
    main()
