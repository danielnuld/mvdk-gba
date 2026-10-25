"""Call graph of every function in symbols.txt: its bl calls, the functions its literal pool points to, and the ROM
data words pointing at it (action tables, etc.). usage (WSL build dir, after make): python3 tools/graph.py > graph.txt
line: name addr size | calls | pointers | data words (first 8) count"""
import re, struct, bisect, collections
rom = open('baserom.gba', 'rb').read()
funcs = {}
for l in open('symbols.txt'):
    if l.strip() and not l.startswith('#'):
        a, n, s, k = l.split()[:4]
        if k in ('thumb', 'arm'):
            funcs[int(a, 16)] = (n, int(s, 16), k)
starts = sorted(funcs)
names = {v[0]: a for a, v in funcs.items()}
def owner(a):
    i = bisect.bisect_right(starts, a) - 1
    if i >= 0 and a < starts[i] + funcs[starts[i]][1]:
        return starts[i]
calls = collections.defaultdict(set); ptrs = collections.defaultdict(set)
pool = set()
for l in open('build/rom.s'):
    m = re.search(r'@ ([0-9A-F]{8})', l)
    if not m: continue
    at = int(m.group(1), 16); f = owner(at)
    if f is None: continue
    b = re.match(r'\s+bl (sub_\w+)', l)
    if b and b.group(1) in names: calls[f].add(names[b.group(1)])
    p = re.match(r'\s+ldr \w+, \[pc, #(0x[0-9a-f]+|\d+)\]', l)
    if p:
        la = ((at + 4) & ~3) + int(p.group(1), 0); pool.add(la)
        w = struct.unpack_from('<I', rom, la - 0x08000000)[0]
        if (w & ~1) in funcs and w & ~1 != f: ptrs[f].add(w & ~1)
data = collections.defaultdict(list)
for o in range(0, len(rom) - 3, 4):
    a = 0x08000000 + o
    if owner(a) is not None or a in pool: continue
    w = struct.unpack_from('<I', rom, o)[0]
    t = w & ~1
    if t in funcs and (w & 1) == (funcs[t][2] == 'thumb'):
        data[t].append(a)
for a in starts:
    n, s, k = funcs[a]
    print(n, f'{a:08X}', s, '|', ' '.join(funcs[c][0][4:] for c in sorted(calls[a])), '|',
          ' '.join(funcs[c][0][4:] for c in sorted(ptrs[a])), '|', ' '.join(f'{d:08X}' for d in data[a][:8]), len(data[a]))
