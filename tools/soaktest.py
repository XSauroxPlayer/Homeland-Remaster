"""Soak test: every world the game has, loaded, saved and loaded back, hunting crashes and objects
that vanish on the way.

For each place (world file and cell) a new game is started on the hidden desktop
(tools/playtest.py), moved there with HOMELAND_LOADWORLD, dumped with every object
(HOMELAND_WORLDDUMP + _OBJECTS), saved into slot 10 and loaded back (HOMELAND_SAVELOAD), and
dumped again. The two dumps are compared class by class: what is missing after the load, or
duplicated, is reported. The stairs found in each dump add the places they lead to, so starting
from Lauriston the test walks the whole game; the world map also gets a run at the middle of each
of its lands. Only the map in memory (the lands around the party) is dumped.

The settings file given with --ini must have AutoSave=0 (a change of world would save over
run\\autosave). run\\saved (the slots' descriptions) is put back and run\\save10 deleted after each
run.

    python -I tools/soaktest.py --ini <test.ini> --out <folder> [--limit N] [--only World.hld]
        [--start Volcano2.hld,58,47 ...]
"""
import argparse
import collections
import os
import re
import shutil
import struct
import subprocess
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
RUN = REPO / "run"
INTRO = "155 wait:2 163 163 163 163 163 163 163 163 163 163 160".split()
START = [("World.hld", 300, 120)]  # Lauriston


def parse(path):
    """(object counts by class, players by class, stairs destinations, lands) of a dump."""
    objects, players, stairs, lands = collections.Counter(), collections.Counter(), set(), []
    if not path.exists():
        return None
    for line in path.read_text("latin-1").splitlines():
        if line.startswith("object "):
            parts = line.split()
            objects[parts[2]] += 1
            for item in re.findall(r"\[(\w+) [^\]]*x(\d+) magic=\d\]", line):
                objects["in:" + item[0]] += 1
            m = re.search(r" to=([^,]+),(-?\d+),(-?\d+)", line)
            if m and m.group(1):
                stairs.add((m.group(1), int(m.group(2)), int(m.group(3))))
        elif line.startswith("player "):
            if " offmap" not in line:
                players[line.split()[2]] += 1
        elif line.startswith("land "):
            m = re.match(r"land (.*) file=(\S*) box=(-?\d+),(-?\d+)-(-?\d+),(-?\d+)", line)
            if m:
                lands.append((m.group(2), *map(int, m.groups()[2:])))
    return objects, players, stairs, lands


def world_middle(world):
    """The middle cell of a world's first land, read from its .hld (LandInfo: a CRect first)."""
    d = (RUN / "tmp" / world).read_bytes() if (RUN / "tmp" / world).exists() else (RUN / "original" / world).read_bytes()
    i = d.find(b"LandInfo") + len(b"LandInfo")
    l, t, r, b = struct.unpack_from("<4i", d, i)
    return (l + r) // 2, (t + b) // 2


def run_one(args, world, x, y, name):
    dump = Path(args.out) / f"{name}.txt"
    after = Path(str(dump) + ".after")
    dump.unlink(missing_ok=True)
    after.unlink(missing_ok=True)
    env = dict(os.environ, HOMELAND_LOADWORLD=f"{world},{x},{y}", HOMELAND_WORLDDUMP=str(dump),
               HOMELAND_WORLDDUMP_OBJECTS="1", HOMELAND_SAVELOAD="1",
               HOMELAND_WORLDDUMP_LANDS="-", HOMELAND_DUMPDELAY="3000")  # the map in memory only: loading every land takes minutes
    cmd = [sys.executable, "-I", str(REPO / "tools" / "playtest.py"), "--setup", "--exe",
           str(RUN / "HomelandRemasterGame.exe"), "--ini", args.ini, "--gap", "1", *INTRO, f"wait:{args.wait}"]
    saved = (RUN / "saved").read_bytes()
    try:
        out = subprocess.run(cmd, env=env, capture_output=True, text=True, timeout=600).stdout
    finally:
        (RUN / "saved").write_bytes(saved)
        shutil.rmtree(RUN / "save10", ignore_errors=True)
    status = "crash" if "exited with code" in out else "hung" if "HUNG" in out else "ok"
    return status, out, parse(dump), parse(after)


def compare(before, after):
    """Lines about what changed between the dumps (moving people change cells, not counts)."""
    notes = []
    for kind, a, b in (("object", before[0], after[0]), ("player", before[1], after[1])):
        for cls in sorted(set(a) | set(b)):
            if a[cls] != b[cls]:
                notes.append(f"{kind} {cls}: {a[cls]} -> {b[cls]}")
    return notes


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--ini", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--wait", type=int, default=25, help="seconds after the intro (dump at 5 s, load, dump 3 s later)")
    ap.add_argument("--limit", type=int, default=100)
    ap.add_argument("--only", help="test only this world file")
    ap.add_argument("--start", nargs="*", help="places to begin with, world.hld,x,y (default: Lauriston)")
    ap.add_argument("--all", action="store_true", help="then every world file the stairs did not lead to, at its middle")
    args = ap.parse_args()
    if "AutoSave=0" not in Path(args.ini).read_text("latin-1").replace(" ", ""):
        sys.exit("the ini must have AutoSave=0")
    Path(args.out).mkdir(parents=True, exist_ok=True)
    report = open(Path(args.out) / "report.txt", "a", encoding="utf-8")
    start = [(w, int(x), int(y)) for w, x, y in (p.split(",") for p in args.start)] if args.start else START
    todo, seen_worlds, done = list(start), set(), 0
    while done < args.limit:
        if not todo and args.all:
            rest = sorted(p.name for p in (RUN / "original").glob("*.hld") if p.name.lower() not in seen_worlds)
            rest += [] if "remasterdepths.hld" in seen_worlds else ["RemasterDepths.hld"]
            args.all = False
            todo = [(w, *world_middle(w)) for w in rest]
        if not todo:
            break
        world, x, y = todo.pop(0)
        key = world.lower()
        if args.only and key != args.only.lower():
            continue
        name = f"{Path(world).stem}_{x}_{y}"
        status, out, before, after = run_one(args, world, x, y, name)
        done += 1
        if before is None or after is None:
            notes = ["no dump" if before is None else "no dump after the load"]
        else:
            notes = compare(before, after)
        line = f"{name}: {status}, {sum(before[0].values()) if before else 0} objects" + "".join(f"\n    {n}" for n in notes)
        print(line, flush=True)
        report.write(line + "\n")
        report.flush()
        if status == "crash":
            (Path(args.out) / f"{name}.log").write_text(out, encoding="utf-8")
        if before is None:
            continue
        if key not in seen_worlds:
            seen_worlds.add(key)
            if key == "world.hld":  # the middle of each land of the world map
                for f, l, t, r, b in before[3]:
                    if f and (r - l) * (b - t) > 0:
                        todo.append((world, (l + r) // 2, (t + b) // 2))
        for dest in sorted(before[2]):
            if dest[0].lower() not in seen_worlds and all(dest[0].lower() != w.lower() for w, _, _ in todo):
                todo.append(dest)


if __name__ == "__main__":
    main()
