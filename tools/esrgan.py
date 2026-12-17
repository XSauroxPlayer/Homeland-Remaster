"""Real-ESRGAN on the CPU (ncnn, Vulkan off): never on the graphics card.

realesrgan-ncnn-vulkan (2022 build) hangs the RTX 5070 Ti: NVIDIA Xid 13 "SM Warp
Exception: MMU Fault", then endless Xid 153 errors, black screen, the PC had to be
switched off (2026-11-27, 11-28, 12-17: each time the last HD file was written in the
same second as the first fault). It also turned some pictures into noise. So the
models run here with the ncnn Python package on the CPU, half the cores, below
normal priority, tile by tile like the Vulkan tool (10 pixels of replicated margin).

Models: the .param/.bin files of realesrgan-ncnn-vulkan (REALESRGAN_MODELS env var,
default D:\\Programmi\\realesrgan\\models). Needs `pip install ncnn numpy pillow`.

    python -I tools/esrgan.py <model> <scale> <in.png> <out.png>
"""
import ctypes
import os
import sys
from pathlib import Path

import ncnn
import numpy as np
from PIL import Image

MODELS = Path(os.environ.get('REALESRGAN_MODELS', r'D:\Programmi\realesrgan\models'))
TILE = 128
PAD = 10
_nets = {}


def _below_normal():
    if os.name == 'nt':
        k = ctypes.windll.kernel32
        k.SetPriorityClass(k.GetCurrentProcess(), 0x4000)  # BELOW_NORMAL_PRIORITY_CLASS


def _net(model, scale):
    name = model if model.startswith('realesrgan') else f'{model}-x{scale}'
    if name not in _nets:
        _below_normal()
        net = ncnn.Net()
        net.opt.use_vulkan_compute = False
        net.opt.num_threads = max(1, (os.cpu_count() or 2) // 2)
        assert not net.opt.use_vulkan_compute
        if net.load_param(str(MODELS / f'{name}.param')) or net.load_model(str(MODELS / f'{name}.bin')):
            raise FileNotFoundError(MODELS / name)
        _nets[name] = net
    return _nets[name]


def upscale_array(model, scale, rgb):
    """uint8 HxWx3 -> uint8 (H*scale)x(W*scale)x3."""
    net = _net(model, scale)
    h, w, _ = rgb.shape
    src = np.pad(rgb.astype(np.float32) / 255, ((PAD, PAD), (PAD, PAD), (0, 0)), mode='edge')
    out = np.zeros((h * scale, w * scale, 3), np.float32)
    for y in range(0, h, TILE):
        for x in range(0, w, TILE):
            th, tw = min(TILE, h - y), min(TILE, w - x)
            tile = np.ascontiguousarray(src[y:y + th + 2 * PAD, x:x + tw + 2 * PAD].transpose(2, 0, 1))
            ex = net.create_extractor()
            ex.input('data', ncnn.Mat(tile))
            ret, res = ex.extract('output')
            assert ret == 0, ret
            res = np.array(res).transpose(1, 2, 0)
            p = PAD * scale
            out[y * scale:(y + th) * scale, x * scale:(x + tw) * scale] = res[p:p + th * scale, p:p + tw * scale]
    return np.clip(np.rint(out * 255), 0, 255).astype(np.uint8)


def upscale(model, scale, src, dst):
    rgb = np.array(Image.open(src).convert('RGB'))
    Image.fromarray(upscale_array(model, scale, rgb)).save(dst)


if __name__ == '__main__':
    m, s, a, b = sys.argv[1:5]
    upscale(m, int(s), a, b)
