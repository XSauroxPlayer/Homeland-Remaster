r"""Pictures the remaster adds to the game's resources, drawn from original ones.

    python -I tools/newimg.py [--sheet out.png]

Each entry of NEW takes an original bitmap (src/res), paints its words over with
other ones (tools/langimg.py: same erase, fonts and options as lang/<lang>/images.txt)
and writes a new bitmap of the same depth into src/res, named in Homeland.rc.
The HD twins come from tools/hdui.py like every other picture, the translations
from lang/<lang>/images.txt.
"""
import argparse
import sys
from pathlib import Path

from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
import langimg  # noqa: E402

RES = langimg.REPO / 'src' / 'res'

# (original file, new file, label as in images.txt without the picture names)
NEW = [(f'GameQuick{state}.bmp', f'GameAuto{state}.bmp', '2,3,98,17 = QuickSave = AutoSave')
       for state in ('Used', 'Selected', 'Over', 'Empty')]
# the slot panel of the load window without its QuickSave: the remaster puts the
# QuickSave and AutoSave buttons side by side there (an empty translation erases)
NEW.append(('LoadGameSelectBox.bmp', 'LoadGameSelectBox2.bmp', '78,158,181,180 = QuickSave = '))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--sheet')
    args = ap.parse_args()
    sheet = []
    for src, dst, spec in NEW:
        _, label = langimg.parse_label('x ' + spec, f'NEW {dst}')
        original = Image.open(RES / src)
        made, _ = langimg.make(original, [label], 1, 0)
        langimg.save_1x(made, original, RES / dst)
        print(f'{src} -> {dst}')
        sheet.append(Image.open(RES / dst).convert('RGB'))
    if args.sheet:
        out = Image.new('RGB', (max(i.width for i in sheet), sum(i.height + 2 for i in sheet)), 'magenta')
        y = 0
        for i in sheet:
            out.paste(i, (0, y))
            y += i.height + 2
        out.resize((out.width * 4, out.height * 4), Image.NEAREST).save(args.sheet)


if __name__ == '__main__':
    main()
