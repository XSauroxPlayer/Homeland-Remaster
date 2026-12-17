"""Makes the game font with accented letters: src/res/Alphabet_Accents.bmp.

    python -I tools/font.py

The original font (src/res/Alphabet_13x13_Bold_Ariel.BMP, IDB_ALPHABET3) has two
rows of 48 cells, 13x16, for ' '..'~'; letters are palette index 2 on 0. This adds
a third row with ACCENTS (the same list as CDDString::LetterIndex and
tools/hdui.py): each is its plain letter with a two-pixel-thick grave or acute
accent drawn above it (lowercase: rows 1-2, over the x-height; capitals: rows 0-1,
over the cap height; the dot of i is taken away).
"""
from pathlib import Path

import numpy as np
from PIL import Image

RES = Path(__file__).resolve().parent.parent / 'src' / 'res'
SRC, DST = RES / 'Alphabet_13x13_Bold_Ariel.BMP', RES / 'Alphabet_Accents.bmp'
CELL_W, CELL_H, ROW, INK = 13, 16, 48, 2
ACCENTS = 'àáèéìíòóùúÀÈÉÌÒÙ'
GRAVE, ACUTE = '\u0300', '\u0301'


def cell(a, i):
    r, c = divmod(i, ROW)
    return a[r * CELL_H:(r + 1) * CELL_H, c * CELL_W:(c + 1) * CELL_W]


def accented(a, ch):
    import unicodedata
    base, mark = unicodedata.normalize('NFD', ch)
    g = cell(a, ord(base) - 32).copy()
    if base == 'i':
        g[:4] = 0  # the dot
    ys, xs = np.nonzero(g == INK)
    top = 1 if base.islower() else 0
    c = (xs.min() + xs.max() + 1) // 2  # the stroke's middle column, right of the centre
    cols = [(c - 2, c - 1), (c - 1, c)] if mark == GRAVE else [(c, c + 1), (c - 1, c)]
    for row, (x0, x1) in zip((top, top + 1), cols):
        g[row, max(x0, 0):x1 + 1] = INK
    return g


def main():
    im = Image.open(SRC)
    a = np.array(im)
    assert a.shape == (2 * CELL_H, ROW * CELL_W)
    out = np.zeros((3 * CELL_H, ROW * CELL_W), np.uint8)
    out[:2 * CELL_H] = a
    for k, ch in enumerate(ACCENTS):
        out[2 * CELL_H:, k * CELL_W:(k + 1) * CELL_W] = accented(a, ch)
    res = Image.fromarray(out, 'P')
    res.putpalette(im.getpalette())
    res.save(DST)
    print(DST)


if __name__ == '__main__':
    main()
