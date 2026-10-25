"""Does a function's C compile to the ROM's bytes? Compiles its source file with agbcc, links the object so the
function lands at its ROM address (every other function of symbols.txt defined where it is, so BLs resolve as in
the ROM), and compares the function's bytes with the ROM's; on a difference, the first differing instructions.

usage (WSL, repo root): python3 tools/check.py <function> [src/file.c]   (default: the .c that defines it)
exit 0: match. Environment: AGBCC (default /root/agbcc/agbcc), CFLAGS (default the game's, see FLAGS)
"""
import os
import re
import subprocess
import sys
import tempfile

import capstone

ROM = 0x08000000
AGBCC = os.environ.get('AGBCC', '/root/agbcc/agbcc')
FLAGS = os.environ.get('CFLAGS', '-mthumb-interwork -O2 -fhex-asm').split()


def symbols():
    out = {}
    for line in open('symbols.txt'):
        if line.strip() and not line.startswith('#'):
            a, name, size, kind = line.split()[:4]
            out[name] = (int(a, 16), int(size, 16), kind)
    return out


def source_of(name):
    for root, _, files in os.walk('src'):
        for f in files:
            p = os.path.join(root, f)
            if f.endswith('.c') and re.search(rf'^\w[\w\s\*]*\b{name}\s*\(', open(p).read(), re.M):
                return p
    sys.exit(f'{name}: no src/*.c defines it')


def run(cmd, **kw):
    r = subprocess.run(cmd, capture_output=True, text=True, **kw)
    if r.returncode:
        sys.exit(f'{cmd[0]}: {r.stderr.strip() or r.stdout.strip()}')
    return r.stdout


def build(src, name, syms, tmp):
    """-> the function's bytes as compiled and placed at its ROM address"""
    pre = run(['cpp', '-nostdinc', '-undef', '-Iinclude', src])
    asm = run([AGBCC] + FLAGS + ['-o', '-'], input=pre)
    s, o, elf, bin_ = (os.path.join(tmp, x) for x in ('f.s', 'f.o', 'f.elf', 'f.bin'))
    open(s, 'w').write(asm)
    run(['arm-none-eabi-as', '-mcpu=arm7tdmi', '-mthumb-interwork', s, '-o', o])
    offs = {m.group(2): int(m.group(1), 16) for m in re.finditer(r'^([0-9a-f]+) [Tt] (\w+)$', run(['arm-none-eabi-nm', o]), re.M)}
    if name not in offs:
        sys.exit(f'{name}: not in {src}')
    addr, size, _ = syms[name]
    defined = set(offs)
    # every other symbol where it is, Thumb functions marked as such (else ld puts an interworking stub on BLs)
    ss, so = os.path.join(tmp, 'syms.s'), os.path.join(tmp, 'syms.o')
    with open(ss, 'w') as f:
        for n, (a, _, k) in syms.items():
            if n not in defined:
                f.write(f'.global {n}\n' + (f'.thumb_set {n}, {a:#x}\n' if k == 'thumb' else f'.set {n}, {a:#x}\n'))
    run(['arm-none-eabi-as', '-mthumb-interwork', ss, '-o', so])
    run(['arm-none-eabi-ld', f'-Ttext={addr - offs[name]:#x}', '-o', elf, o, so])
    run(['arm-none-eabi-objcopy', '-O', 'binary', '-j', '.text', elf, bin_])
    return open(bin_, 'rb').read()[offs[name]:offs[name] + size]


def first_diff(a, b, addr, thumb):
    md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB if thumb else capstone.CS_MODE_ARM)
    rom = list(md.disasm(a, addr))
    ours = list(md.disasm(b, addr))
    for k, (x, y) in enumerate(zip(rom, ours)):
        if x.bytes != y.bytes:
            lines = [f'  ROM  {i.address:08X} {i.mnemonic} {i.op_str}' for i in rom[k:k + 4]]
            lines += [f'  ours {i.address:08X} {i.mnemonic} {i.op_str}' for i in ours[k:k + 4]]
            return '\n'.join(lines)
    return f'  sizes: ROM {len(a)} bytes, ours {len(b)}'


def main():
    name = sys.argv[1]
    syms = symbols()
    if name not in syms:
        sys.exit(f'{name}: not in symbols.txt')
    src = sys.argv[2] if len(sys.argv) > 2 else source_of(name)
    addr, size, kind = syms[name]
    rom = open('baserom.gba', 'rb').read()[addr - ROM:addr - ROM + size]
    with tempfile.TemporaryDirectory() as tmp:
        ours = build(src, name, syms, tmp)
    if ours == rom:
        print(f'{name}: OK')
        return 0
    print(f'{name}: differs\n{first_diff(rom, ours, addr, kind == "thumb")}')
    return 1


if __name__ == '__main__':
    sys.exit(main())
