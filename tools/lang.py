r"""Translations of the game's scripts (*.smb): extract, check, build.

    python -I tools/lang.py extract <game dir> <out dir>   English texts -> <out dir>\<Script>.txt
    python -I tools/lang.py check <game dir> <lang>        lang\<lang>\scripts\*.txt against the English
    python -I tools/lang.py build <game dir> <lang>        -> <game dir>\Lang\<lang>\<Script>.smb
    python -I tools/lang.py build <game dir> en            the English scripts with FIXES only

Check and build also do the interface texts (src/Translate.h): the lines
`English = translation` of lang\<lang>\glossary.txt and then lang\<lang>\strings.txt
(which wins), `#` comments, become <game dir>\Lang\<lang>\Strings.txt. A line with
printf fields (%s, %d...) is a pattern: the translation must have the same fields
in the same order. Build also makes the pictures of lang\<lang>\images.txt
(tools/langimg.py), copies lang\<lang>\*.html (the manual) next to the game, and
lang\en\Journal.txt (the J key's journal) there too, lang\<lang>\Journal.txt into
<game dir>\Lang\<lang>.

A script is lines of commands (NODE, IF, SET, OPTIONS, TAKEITEM $Item$ ...) and
text. Only the text is translated, so the commands, flags, node and item names
stay exactly as the game expects:
- a run of text lines in a node (the game joins them with blanks; $LINE starts a
  new paragraph) is one block, `== NODE#k` (k-th run of the node);
- an option line, `[IF cond] NEXTNODE text`, gives its text as `== NODE>k`;
- a node name defined again (the game only finds the first) is NODE@2, @3...
A translation file is the same blocks: `== <id>` then the text, on as many lines
as wanted (they are joined with blanks and wrapped again for the script).
Tokens the game replaces ($PLAYER, $DOG, $LINE, $CALL NODE, RANDOM_MESSAGE) must
stay as in the English block; $he and $his (he/she, his/her) may be left out, as
Italian needs no pronoun there. Blocks left out stay English. FIXES mends the
original scripts' mistakes in every language.
lang/additions/<Script>.txt holds the remaster's own nodes, in English and script syntax:
a node the script already has is replaced where it stands, a new one goes at the end. They
are part of "the English" above, so they are translated like the rest.
Texts are UTF-8 here and Windows-1252 in the scripts (the game's 8-bit text).
"""
import re
import subprocess
import sys
import textwrap
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))  # python -I leaves it out
from smb2dat import decode, ran0

REPO = Path(__file__).resolve().parent.parent
SCRIPTS = ['Talk', 'Lauriston', 'Buolkaloch', 'Books', 'Harbordale', 'Winds', 'AFOL', 'Dead', 'Quests']
SRC = REPO / 'src' / 'Message.cpp'
COMMANDS = set(re.findall(r'szCommand == CString\("(\w+)"\)', SRC.read_text('latin-1'))) | {'IF', 'NODE', 'OPTIONS'}
TOKENS = re.compile(r'\$CALL\s+\w+|\$PLAYER|\$DOG|\$he\b|\$his\b|\$LINE|RANDOM_MESSAGE')
OPTIONAL = {'$he', '$his'}
WIDTH = 76
# (script, line as it is, as it should be): node headers without NODE, which made
# the game show the nodes' lines as answers of the node before
FIXES = [('Lauriston', 'KELLERY_H5', 'NODE KELLERY_H5'), ('Lauriston', 'KELLERY_H5_NO', 'NODE KELLERY_H5_NO')]


def encode(lines):
    out = bytearray()
    for i, line in enumerate(lines):
        assert len(line) < 256, line
        seed, key = ran0(i)
        out.append(len(line) ^ key)
        for b in line:
            seed, key = ran0(seed)
            out.append(b ^ key)
    return bytes(out)


def is_command(line):
    s = line.strip()
    return not s or s[0] == '#' or s.split()[0] in COMMANDS


def option_split(line):
    """(prefix kept as it is, text) of an option line."""
    s = line.strip()
    pre = ''
    if s.startswith('IF '):
        if 'HAVEITEM' in s:
            a = s.index('$'); b = s.index('$', a + 1)
            pre, s = s[:b + 1] + ' ', s[b + 1:].lstrip()
        else:
            cond = s.split(None, 2)
            pre, s = 'IF ' + cond[1] + ' ', cond[2] if len(cond) > 2 else ''
    node, _, text = s.partition(' ')
    return pre + node, text.strip()


def parse(lines):
    """[(kind, id, first line, last line + 1, prefix)] of the translatable parts."""
    parts, node, runs, opts, in_opts, i, seen = [], None, 0, 0, False, 0, {}
    while i < len(lines):
        s = lines[i].strip()
        if s.startswith('NODE ') or s == 'NODE':
            node = s[5:].strip()
            seen[node] = seen.get(node, 0) + 1
            if seen[node] > 1:  # a node defined twice (the game uses the first)
                node += f'@{seen[node]}'
            runs, opts, in_opts = 0, 0, False
        elif node is None or not s or s[0] == '#':
            pass
        elif s.split()[0] == 'OPTIONS':
            in_opts = True
        elif in_opts:
            pre, text = option_split(s)
            opts += 1
            if text:
                parts.append(('opt', f'{node}>{opts}', i, i + 1, pre))
        elif not is_command(s):
            j = i
            while j < len(lines) and not is_command(lines[j]):
                j += 1
            runs += 1
            parts.append(('text', f'{node}#{runs}', i, j, ''))
            i = j
            continue
        i += 1
    ids = [p[1] for p in parts]
    assert len(ids) == len(set(ids)), [x for x in ids if ids.count(x) > 1][:5]
    return parts


def original(game, name):
    return decode((game / f'{name}.smb').read_bytes()).decode('cp1252').split('\n')


def node_chunks(lines):
    """[(node name, first line, end)] where end is the next NODE line (or the end)."""
    starts = [i for i, l in enumerate(lines) if l.strip().startswith('NODE ')]
    return [(lines[i].strip()[5:].strip(), i, (starts + [len(lines)])[k + 1])
            for k, i in enumerate(starts)]


def add_nodes(lines, name):
    """The remaster's nodes (lang/additions/<Script>.txt, English, script syntax): a node
    the script already has replaces its first definition where it stands, a new one goes at
    the end."""
    path = REPO / 'lang' / 'additions' / f'{name}.txt'
    if not path.exists():
        return lines
    extra = path.read_text('utf-8').replace('\r', '').split('\n')
    extra = [l for l in extra if not l.startswith('//')]  # notes for us, not for the game
    out = list(lines)
    for node, a, b in node_chunks(extra):
        chunk = [l.rstrip() for l in extra[a:b]]
        while chunk and not chunk[-1]:
            chunk.pop()
        chunk.append('')
        for l in chunk:
            assert len(l.encode('cp1252')) < 256, (name, l)
        old = [(x, y) for n, x, y in node_chunks(out) if n == node]
        if old:
            x, y = old[0]
            out[x:y] = chunk
        else:
            out += chunk
    return out


def english(game, name):
    lines = original(game, name)
    for script, old, new in FIXES:
        if script == name:
            hits = [i for i, l in enumerate(lines) if l.strip() == old]
            assert len(hits) == 1, (name, old)
            lines[hits[0]] = new
    lines = add_nodes(lines, name)
    texts = {}
    for kind, pid, a, b, pre in parse(lines):
        if kind == 'text':
            texts[pid] = ' '.join(l.strip() for l in lines[a:b])
        else:
            texts[pid] = option_split(lines[a])[1]
    return lines, texts


def read_blocks(path):
    blocks, cur = {}, None
    for line in path.read_text('utf-8').split('\n'):
        if line.startswith('== '):
            cur = line[3:].strip()
            assert cur not in blocks, (path.name, cur)
            blocks[cur] = []
        elif cur is not None:
            blocks[cur].append(line.strip())
    return {k: ' '.join(x for x in v if x) for k, v in blocks.items()}


FONT = set('àáèéìíòóùúÀÈÉÌÒÙ')  # the accented letters the game's font has (tools/font.py)
FIELD = re.compile(r'%%|%[-+ #0-9.lh]*[sdiuxXfgecp]')


def fields(s):
    return [f[-1] for f in FIELD.findall(s) if f != '%%']


def read_pairs(path):
    pairs = {}
    if path.exists():
        for line in path.read_text('utf-8').split('\n'):
            if ' = ' in line and not line.lstrip().startswith('#'):
                k, v = line.split(' = ', 1)
                pairs[k.strip()] = v.strip()
    return pairs


def check_strings(lang):
    blocks = read_pairs(REPO / 'lang' / lang / 'glossary.txt')
    blocks.update(read_pairs(REPO / 'lang' / lang / 'strings.txt'))
    errors = []
    for k, v in blocks.items():
        if not v:
            errors.append(f'strings: {k}: no translation')
        if fields(k) != fields(v):
            errors.append(f'strings: {k}: fields {fields(k)} but {fields(v)}')
        bad = {c for c in v if ord(c) > 126 and c not in FONT}
        if bad:
            errors.append(f'strings: {k}: letters the font lacks: {"".join(sorted(bad))}')
    return blocks, errors


def tokens(s):
    return sorted(re.sub(r'\s+', ' ', t) for t in TOKENS.findall(s) if t not in OPTIONAL)


def check_one(game, lang, name, quiet=False):
    _, en = english(game, name)
    path = REPO / 'lang' / lang / 'scripts' / f'{name}.txt'
    it = read_blocks(path) if path.exists() else {}
    errors = [f'{name}: {k}: not in the English script' for k in it if k not in en]
    for k, v in it.items():
        extra = set(TOKENS.findall(v)) & OPTIONAL - set(TOKENS.findall(en.get(k, '')))
        if extra:
            errors.append(f'{name}: {k}: {sorted(extra)} not in the English')
        if k in en and tokens(v) != tokens(en[k]):
            errors.append(f'{name}: {k}: tokens {tokens(v)} != {tokens(en[k])}')
        if k in en and not v:
            errors.append(f'{name}: {k}: empty')
        try:
            v.encode('cp1252')
        except UnicodeEncodeError as e:
            errors.append(f'{name}: {k}: {e}')
    if not quiet:
        print(f'{name}: {sum(k in it for k in en)} of {len(en)} blocks translated')
    return errors


def wrap(text):
    lines = textwrap.wrap(text, WIDTH, break_long_words=False, break_on_hyphens=False)
    out = []
    for l in lines:  # a text line must not look like a command or a comment
        if out and (l[0] == '#' or l.split()[0] in COMMANDS):
            first, _, rest = l.partition(' ')
            out[-1] += ' ' + first
            l = rest
        if l:
            out.append(l)
    return out


def build_one(game, lang, name):
    lines, en = english(game, name)
    path = REPO / 'lang' / lang / 'scripts' / f'{name}.txt'
    it = read_blocks(path) if lang != 'en' and path.exists() else {}
    out = list(lines)
    for kind, pid, a, b, pre in reversed(parse(lines)):
        if pid not in it:
            continue
        if kind == 'text':
            out[a:b] = wrap(it[pid])
        else:
            out[a] = f'{pre} {it[pid]}'
    data = encode([l.encode('cp1252') for l in out])
    dst = game / 'Lang' / lang / f'{name}.smb'
    dst.parent.mkdir(parents=True, exist_ok=True)
    dst.write_bytes(data)
    return dst


def main():
    cmd, game = sys.argv[1], Path(sys.argv[2])
    if cmd == 'extract':
        out = Path(sys.argv[3])
        out.mkdir(parents=True, exist_ok=True)
        for name in SCRIPTS:
            assert encode([l.encode('cp1252') for l in original(game, name)]) == (game / f'{name}.smb').read_bytes()
            lines, en = english(game, name)
            with open(out / f'{name}.txt', 'w', encoding='utf-8', newline='\n') as f:
                for k, v in en.items():
                    f.write(f'== {k}\n{v}\n\n')
            print(name, len(en), 'blocks', sum(len(v.split()) for v in en.values()), 'words')
    elif cmd == 'check':
        errors = [e for name in SCRIPTS for e in check_one(game, sys.argv[3], name)]
        strings, more = check_strings(sys.argv[3])
        errors += more
        if strings:
            print('strings:', len(strings), 'lines')
        print('\n'.join(errors) or 'ok')
        sys.exit(1 if errors else 0)
    elif cmd == 'build':
        lang = sys.argv[3]
        errors = [e for name in SCRIPTS for e in check_one(game, lang, name, True)]
        if errors:
            sys.exit('\n'.join(errors))
        strings, more = check_strings(lang)
        if more:
            sys.exit('\n'.join(more))
        for name in SCRIPTS:
            print(build_one(game, lang, name))
        if strings:
            dst = game / 'Lang' / lang / 'Strings.txt'
            dst.write_bytes(''.join(f'== {k}\r\n{v}\r\n\r\n' for k, v in strings.items()).encode('cp1252'))
            print(dst)
        for page in (REPO / 'lang' / lang).glob('*.html'):  # the manual, next to the game
            (game / page.name).write_bytes(page.read_bytes())
            print(game / page.name)
        # the journal (J key): English next to the game, a translation in Lang\<lang>
        (game / 'Journal.txt').write_bytes((REPO / 'lang' / 'en' / 'Journal.txt').read_bytes())
        if (REPO / 'lang' / lang / 'Journal.txt').exists() and lang != 'en':
            (game / 'Lang' / lang / 'Journal.txt').write_bytes((REPO / 'lang' / lang / 'Journal.txt').read_bytes())
            print(game / 'Lang' / lang / 'Journal.txt')
        if (REPO / 'lang' / lang / 'images.txt').exists():  # the words drawn in pictures
            subprocess.run([sys.executable, '-I', str(REPO / 'tools' / 'langimg.py'), str(game), lang], check=True)


if __name__ == '__main__':
    main()
