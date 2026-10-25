"""Every object type: its descriptor (sub_08038D1C's tables: 16 common at 0x08706FC8, then the per-world sets listed
at 0x080B512C, 12 bytes each {table, ?, count}), its animation count and the check functions its actions use (+24).
usage (repo root): python3 tools/objtypes.py [--funcs]   (--funcs: each check function and the types using it)"""
import struct, sys, collections
R = 0x08000000
rom = open('baserom.gba', 'rb').read()
u8 = lambda a: rom[a - R]
u16 = lambda a: struct.unpack_from('<H', rom, a - R)[0]
u32 = lambda a: struct.unpack_from('<I', rom, a - R)[0]
ok = lambda a: R <= a < R + len(rom)
funcs = {}
for l in open('symbols.txt'):
    if l.strip() and not l.startswith('#'):
        a, n, s, k = l.split()[:4]
        if k in ('thumb', 'arm'): funcs[int(a, 16)] = n
tables = [('common', 0x08706FC8, 16)]
for i, base in enumerate(range(0x080B512C, 0x080B518C, 12)):
    tables.append((f'set{i}', u32(base), u16(base + 8)))
seen = {}
uses = collections.defaultdict(set)   # function -> types
for tname, t, n in tables:
    for k in range(n):
        d = t + k * 0x24
        if d in seen: continue
        typ = u16(d + 4); anims = u32(d); na = u16(d + 0x0A) if False else None
        seen[d] = typ
        cks = set()
        # walk animations until the table pointer leaves the ROM
        a = 0
        while a < 2000:
            lst = u32(anims + a * 0x18) if ok(anims) else 0
            if not ok(lst): break
            arr = u32(lst + 0x24)
            if ok(arr):
                for j in range(u8(lst)):
                    f = u32(arr + j * 0x28 + 0x24) & ~1
                    if f in funcs: cks.add(f)
            a += 1
        for f in cks: uses[f].add(typ)
        print(f'{tname:6} desc {d:08X} type {typ:#04x} anims {a:4} checks {len(cks)}')
if '--funcs' in sys.argv:
    for f in sorted(uses):
        print(funcs[f], ' '.join(f'{t:#04x}' for t in sorted(uses[f])))
