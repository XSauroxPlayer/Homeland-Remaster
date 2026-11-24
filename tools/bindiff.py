r"""Match the functions of 1.03z with those of our build and list the ones that differ.

Inputs are the JSON-lines files written by tools/ghidra/ExportFeatures.java, plus our
linker map for names. Build ours with VC6-like code generation so the code is
comparable: Release with _CL_="-Ob1 -arch:IA32", OutDir build\Cmp\ and IntDir build\obj\Cmp\.

Matching: vtable slots of classes found in both exes first, then unique sets of
referenced strings, then call-graph propagation (aligned callee lists of matched
pairs), repeated until nothing new matches.

Most reported differences are inlining (VC6 inlined CArchive operators, small
getters and base constructors) or tiny functions matched wrongly: read the
decompile before porting anything.

Usage: python -I tools/bindiff.py re/decomp/feat_103z.jsonl re/decomp/feat_cmp.jsonl build/Cmp/Homeland.map \
       re/bin/Homeland_103z.exe build/Cmp/Homeland.exe > out.txt
"""
import collections, difflib, json, re, sys


def load(path):
    funcs = {}
    for line in open(path, encoding='utf-8'):
        f = json.loads(line.replace(',,', ',').replace(',]', ']'))  # older exports
        funcs[f['a']] = f
    return funcs


def load_map(path, src_objs):
    """address (8 hex digits) -> (symbol, obj) for our game's own object files."""
    names = {}
    for line in open(path, encoding='latin1'):
        m = re.match(r'\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+(?:f\s+)?(?:i\s+)?(\S+)$', line)
        if m:
            sym, addr, obj = m.groups()
            names.setdefault(addr, (sym, obj))
    return names


def undecorate(sym):
    m = re.match(r'\?(\?[0-9A-Z_]|[^@]+)@([^@]+)@', sym)
    if not m:
        return sym
    fn, cls = m.groups()
    special = {'?0': cls, '?1': '~' + cls, '?4': 'operator=', '?_G': 'scalar_deleting_dtor', '?_E': 'vector_deleting_dtor'}
    return f"{cls}::{special.get(fn, fn)}"


def is_game(obj):
    return ':' not in obj and obj.lower().endswith('.obj')


def vtables(exe):
    """{class name: [virtual function addresses]} for vtables whose first slot is an
    MFC GetRuntimeClass (mov eax, offset CRuntimeClass; ret)."""
    import pefile, struct
    pe = pefile.PE(exe, fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    img = pe.get_memory_mapped_image()
    text = [s for s in pe.sections if s.Characteristics & 0x20000000]
    def is_code(va):
        return any(base + s.VirtualAddress <= va < base + s.VirtualAddress + s.Misc_VirtualSize for s in text)
    def u32(va):
        return struct.unpack_from('<I', img, va - base)[0]
    def cstr(va):
        try:
            off = va - base
            end = img.index(b'\x00', off, off + 64)
            t = img[off:end]
            return t.decode() if re.fullmatch(rb'[A-Za-z_][A-Za-z0-9_]{1,40}', t) else None
        except (ValueError, IndexError):
            return None
    def follow(va):  # incremental-linking thunks: jmp rel32
        while is_code(va) and img[va - base] == 0xE9:
            va = (va + 5 + struct.unpack_from('<i', img, va - base + 1)[0]) & 0xffffffff
        return va
    out = {}
    for s in pe.sections:
        if s.Characteristics & 0x20000000:
            continue
        lo = base + s.VirtualAddress
        for va in range(lo, lo + s.Misc_VirtualSize - 12, 4):
            f = follow(u32(va))
            if not is_code(f) or img[f - base] != 0xB8 or img[f - base + 5] != 0xC3:
                continue
            rc = u32(f + 1)
            try:
                name = cstr(u32(rc))
            except struct.error:
                continue
            if not name:
                continue
            slots = []
            p = va
            while is_code(u32(p)):
                slots.append(follow(u32(p))); p += 4
            if len(slots) >= 3:
                out.setdefault(name, slots)
    return out


def main():
    old, new = load(sys.argv[1]), load(sys.argv[2])
    names = load_map(sys.argv[3], None)
    def own_code(sym):  # not a library template instantiated in a game object, nor EH funclets
        u = undecorate(sym)
        return not (sym.startswith('__') or u.startswith('?$') or '?$StrTrait' in u or 'ATL::' in u or 'std@@' in sym)
    game_new = {a for a in new if a.lower() in names and is_game(names[a.lower()][1]) and own_code(names[a.lower()][0])}
    # VC6 linked the game objects first: 1.03z library code (MFC 6, CRT) starts here.
    game_old = {a for a in old if a < '004f5f0c'}
    # MFC 6 and MFC 14 differ too much to pair: match only game code with game code.
    old = {a: f for a, f in old.items() if a in game_old}
    new = {a: f for a, f in new.items() if a in game_new}

    match = {}      # old addr -> new addr
    rmatch = {}

    def add(o, n):
        if o in match or n in rmatch:
            return False
        match[o] = n
        rmatch[n] = o
        return True

    def jacc(a, b):
        a, b = set(a), set(b)
        return len(a & b) / len(a | b) if a | b else 0

    def similar(o, n):
        fo, fn = old[o], new[n]
        if fo['str'] or fn['str']:
            if jacc(fo['str'], fn['str']) < 0.5:
                return False
        so, sn = fo['size'], fn['size']
        return 0.33 < (so + 8) / (sn + 8) < 3

    # 0. Virtual functions of MFC classes with the same name, slot by slot.
    if len(sys.argv) > 5:
        vo, vn = vtables(sys.argv[4]), vtables(sys.argv[5])
        votes = collections.Counter()
        for cls in vo.keys() & vn.keys():
            # MFC 6 keeps CObject::AssertValid and Dump virtual in release (slots 3, 4).
            for a, b in zip(vo[cls][:3] + vo[cls][5:], vn[cls]):
                votes[('%08x' % a, '%08x' % b)] += 1
        first_o = {}
        for (a, b), v in votes.most_common():
            first_o.setdefault(a, b)
        seeded = sum(1 for a, b in first_o.items() if a in old and b in new and similar(a, b) and add(a, b))
        print(f"vtables: {len(vo)} classes in 1.03z, {len(vn)} in ours, {len(vo.keys() & vn.keys())} common; seeded {seeded}")

    # 1. Imported API calls and strings, as one signature; match unique ones.
    def sig(f):
        strs = tuple(sorted(set(f['str'])))
        return strs if strs else None
    for pool_old, pool_new in ((old, new),):
        by_old = collections.defaultdict(list)
        by_new = collections.defaultdict(list)
        for a, f in pool_old.items():
            s = sig(f)
            if s: by_old[s].append(a)
        for a, f in pool_new.items():
            s = sig(f)
            if s: by_new[s].append(a)
        for s, lo in by_old.items():
            ln = by_new.get(s, [])
            if len(lo) == 1 and len(ln) == 1:
                add(lo[0], ln[0])

    # 1b. String sets that are unique and close (Jaccard >= 0.6) on both sides.
    str_index = collections.defaultdict(set)
    for a, f in new.items():
        if a not in rmatch:
            for s in set(f['str']):
                str_index[s].add(a)
    for a, f in old.items():
        if a in match or not f['str']:
            continue
        cands = collections.Counter()
        for s in set(f['str']):
            if len(str_index.get(s, ())) <= 5:
                for c in str_index[s]:
                    cands[c] += 1
        scored = sorted(((jacc(f['str'], new[c]['str']), c) for c in cands if c not in rmatch), reverse=True)
        if scored and scored[0][0] >= 0.6 and (len(scored) == 1 or scored[1][0] < scored[0][0] - 0.2):
            add(a, scored[0][1])

    # 2. Call-graph propagation.
    def callee_key(c, side):
        if not re.fullmatch(r'[0-9a-f]{8}', c):
            return 'api:' + c
        if side == 'old':
            return 'm:' + match[c] if c in match else None
        return 'm:' + c if c in rmatch else None

    callers_old = collections.defaultdict(set)
    callers_new = collections.defaultdict(set)
    for a, f in old.items():
        for c in f['calls']:
            callers_old[c].add(a)
    for a, f in new.items():
        for c in f['calls']:
            callers_new[c].add(a)

    changed = True
    while changed:
        changed = False
        votes = collections.Counter()
        for o, n in list(match.items()):
            co, cn = old[o]['calls'], new[n]['calls']
            ko = [callee_key(c, 'old') or '?' for c in co]
            kn = [callee_key(c, 'new') or '?' for c in cn]
            sm = difflib.SequenceMatcher(None, ko, kn, autojunk=False)
            for tag, i1, i2, j1, j2 in sm.get_opcodes():
                if tag in ('equal', 'replace') and i2 - i1 == j2 - j1:
                    for i, j in zip(range(i1, i2), range(j1, j2)):
                        a, b = co[i], cn[j]
                        if a in old and b in new and a not in match and b not in rmatch:
                            votes[(a, b)] += 1
            # callers: unique unmatched caller on each side
            for side_o, side_n in ((callers_old.get(o, set()), callers_new.get(n, set())),):
                uo = [x for x in side_o if x not in match]
                un = [x for x in side_n if x not in rmatch]
                if len(uo) == 1 and len(un) == 1:
                    votes[(uo[0], un[0])] += 1
        # accept pairs whose votes are unambiguous for both sides
        best_o, best_n = {}, {}
        for (a, b), v in votes.items():
            if v > best_o.get(a, (0, None))[0]: best_o[a] = (v, b)
            elif v == best_o[a][0]: best_o[a] = (v, None)
            if v > best_n.get(b, (0, None))[0]: best_n[b] = (v, a)
            elif v == best_n[b][0]: best_n[b] = (v, None)
        for a, (v, b) in best_o.items():
            if b is not None and best_n.get(b, (0, None))[1] == a and similar(a, b):
                if add(a, b):
                    changed = True

    # 3. Report.
    NOISE = {0, 1, -1, 2, 4, 8, 0xc, 0x10, 0x14, 0x18, 0x1c, 0x20, 0xff, 0xffffffff, -2}

    def bag(xs):
        return collections.Counter(x for x in xs if x not in NOISE)

    def diff_bag(a, b):
        ca, cb = bag(a), bag(b)
        return sorted((ca - cb).elements()), sorted((cb - ca).elements())

    def fmt_num(x):
        return str(x) if -1000 < x < 1000 else hex(x & 0xffffffff)

    print(f"matched {len(match)} of {len(old)} 1.03z game functions / {len(new)} of ours")
    rows = []
    for o, n in match.items():
        if n not in game_new:
            continue
        fo, fn = old[o], new[n]
        sym = undecorate(names[n.lower()][0])
        def strs(f):  # without our ASSERT/TRACE expressions and __FILE__ paths
            # Ghidra often leaves short literals undefined in 1.03z: skip them too.
            return {x for x in f['str'] if len(x) > 4 and '\\src\\' not in x and not re.search(r' [!=]= NULL$|^FALSE$', x)}
        ds = (sorted(strs(fo) - strs(fn)), sorted(strs(fn) - strs(fo)))
        df = diff_bag([round(x, 6) for x in fo['flt']], [round(x, 6) for x in fn['flt']])
        di = diff_bag(fo['imm'], fn['imm'])
        api_o = collections.Counter(c for c in fo['calls'] if not re.fullmatch(r'[0-9a-f]{8}', c))
        api_n = collections.Counter(c for c in fn['calls'] if not re.fullmatch(r'[0-9a-f]{8}', c))
        da = (sorted((api_o - api_n).elements()), sorted((api_n - api_o).elements()))
        # Calls to matched game functions; unmatched callees are mostly helpers one compiler inlined.
        # Tiny callees are left out: their matches are unreliable and VC6 inlined many of them.
        def big(a, b):
            return old[a]['size'] >= 48 and new[b]['size'] >= 48
        go = collections.Counter(match[c] for c in fo['calls'] if c in match and big(c, match[c]))
        gn = collections.Counter(c for c in fn['calls'] if c in rmatch and big(rmatch[c], c))
        dg = (sorted(undecorate(names[c.lower()][0]) for c in (go - gn).elements()),
              sorted(undecorate(names[c.lower()][0]) for c in (gn - go).elements()))
        ncalls = (len(fo['calls']), len(fn['calls']))
        score = 10 * (len(ds[0]) + len(ds[1])) + 5 * (len(df[0]) + len(df[1])) \
            + 5 * (len(da[0]) + len(da[1])) + 8 * (len(dg[0]) + len(dg[1]))
        if score == 0:
            continue
        rows.append((score, o, n, sym, ds, df, di, da, dg, ncalls, (fo['size'], fn['size'])))
    rows.sort(key=lambda r: -r[0])
    print(f"\n#### matched game functions that differ: {len(rows)}")
    for score, o, n, sym, ds, df, di, da, dg, ncalls, sizes in rows:
        print(f"\n== {sym}  1.03z {o}  ours {n}  score {score}  size {sizes[0]}/{sizes[1]}  calls {ncalls[0]}/{ncalls[1]}")
        if ds[0] or ds[1]: print(f"   str  only 1.03z {ds[0]}  only ours {ds[1]}")
        if df[0] or df[1]: print(f"   flt  only 1.03z {df[0]}  only ours {df[1]}")
        if da[0] or da[1]: print(f"   api  only 1.03z {da[0]}  only ours {da[1]}")
        if dg[0] or dg[1]: print(f"   call only 1.03z {dg[0]}  only ours {dg[1]}")
        if 0 < len(di[0]) + len(di[1]) <= 16:
            print(f"   imm  only 1.03z {[fmt_num(x) for x in di[0]]}  only ours {[fmt_num(x) for x in di[1]]}")

    print("\n#### our game functions without a match")
    for n in sorted(game_new - set(rmatch)):
        print(f"   {n} {undecorate(names[n.lower()][0])} size {new[n]['size']}")
    print("\n#### unmatched 1.03z functions that reference strings (likely game code)")
    for o in sorted(set(old) - set(match)):
        if old[o]['str']:
            print(f"   {o} size {old[o]['size']} str {old[o]['str'][:4]}")


if __name__ == '__main__':
    main()
