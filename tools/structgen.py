"""A struct from the accesses a group of functions makes to one object (our patched mGBA's watch of it, tools/watch.py's
input): every offset they touch, its size, signed if they load it with ldrsh/ldrsb, padding between; field names
are the offset (named by hand as they are understood).

usage (repo root): python3 tools/structgen.py watch.txt <group> <struct name> [size]
"""
import collections
import sys

import capstone

sys.path.insert(0, __import__('os').path.dirname(__file__))
import watch  # noqa: E402

ROM = 0x08000000


def main():
    path, group, name = sys.argv[1:4]
    total = int(sys.argv[4], 16) if len(sys.argv) > 4 else None
    members = {line.split()[0] for line in open('groups.txt')
               if line.strip() and not line.startswith('#') and line.split()[1] == group}
    funcs = watch.functions()
    starts = [f[0] for f in funcs]
    rom = open('baserom.gba', 'rb').read()
    md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB)
    size, signed, written, users = {}, set(), set(), collections.defaultdict(set)
    for line in open(path):
        pc, off, sz, rw = line.split()
        pc, off, sz = int(pc, 16), int(off, 16), int(sz)
        f = watch.owner(funcs, starts, pc)
        if f not in members:
            continue
        size[off] = max(size.get(off, 0), sz)
        users[off].add(f)
        if rw == 'w':
            written.add(off)
        elif ROM <= pc < ROM + len(rom):
            i = next(md.disasm(rom[pc - ROM:pc - ROM + 2], pc, 1), None)
            if i is not None and i.mnemonic.startswith(('ldrsh', 'ldrsb')):
                signed.add(off)
    types = {1: 'u8', 2: 'u16', 4: 'u32'}
    out, pos = [f'struct {name} {{'], 0
    for off in sorted(size):
        if off < pos:  # a wider access already covers it
            continue
        if off > pos:
            out.append(f'    u8 pad_{pos:02X}[0x{off - pos:X}];')
        t = types[size[off]]
        if off in signed:
            t = 's' + t[1:]
        note = 'written' if off in written else 'read'
        out.append(f'    {t} x{off:02X};  /* {note} by {len(users[off])}: {", ".join(sorted(users[off]))[:60]} */')
        pos = off + size[off]
    if total and total > pos:
        out.append(f'    u8 pad_{pos:02X}[0x{total - pos:X}];')
    out.append('};')
    print('\n'.join(out))


if __name__ == '__main__':
    main()
