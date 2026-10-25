"""One function to decompile: its assembly (build/rom.s), the values of its literal pool (and their names in
symbols.txt, if any) and Ghidra's draft (build/drafts/). usage (repo root, after make and make drafts):
python3 tools/show.py <function>"""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(__file__))
import disasm  # noqa: E402


def main():
    name = sys.argv[1]
    syms = {}
    for line in open('symbols.txt'):
        if line.strip() and not line.startswith('#'):
            a, n, size, kind = line.split()[:4]
            syms[n] = (int(a, 16), int(size, 16), kind)
    if name not in syms:
        sys.exit(f'{name}: not in symbols.txt')
    addr, size, kind = syms[name]
    asm = open('build/rom.s').read()
    m = re.search(rf'^{name}:\n(.*?)(?=^\s*\.(thumb|arm)\n|\Z)', asm, re.M | re.S)
    print(f'===== {name}: {size} bytes, {kind}, at {addr:08X}')
    print(m.group(1).rstrip() if m else '(no assembly: make first)')
    disasm.load('baserom.gba')
    pools = sorted(disasm.analyse(addr, kind == 'thumb')[1])
    by_addr = {a: n for n, (a, _, _) in syms.items()}
    print('--- literal pool')
    for p in pools:
        v = disasm.word(p)
        print(f'  {p:08X}: {v:08X}  {by_addr.get(v, by_addr.get(v & ~1, ""))}')
    d = f'build/drafts/{name}.c'
    print('--- draft\n' + (open(d).read().strip() if os.path.exists(d) else '(no draft: make drafts)'))


if __name__ == '__main__':
    main()
