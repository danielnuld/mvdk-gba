"""Library functions the game links (agbcc's libgcc and libc, built from public sources) found in the ROM by their
bytes, relocated fields masked: they get their library names in symbols.txt and group `lib` in groups.txt.

usage (WSL, repo root): python3 tools/libmatch.py /root/agbcc/libgcc.a /root/agbcc/libc.a [--write]
"""
import re
import subprocess
import sys
import tempfile

ROM = 0x08000000


def functions(archive):
    """-> [(name, bytes, mask)] for every function of every object in the archive"""
    out = []
    with tempfile.TemporaryDirectory() as d:
        members = subprocess.run(['arm-none-eabi-ar', 't', archive], capture_output=True, text=True).stdout.split()
        subprocess.run(['arm-none-eabi-ar', 'x', archive], cwd=d, check=True)
        for m in sorted(set(members)):
            o = f'{d}/{m}'
            syms = subprocess.run(['arm-none-eabi-nm', '-S', '--defined-only', o], capture_output=True, text=True).stdout
            subprocess.run(['arm-none-eabi-objcopy', '-O', 'binary', '-j', '.text', o, f'{o}.bin'], check=True)
            text = open(f'{o}.bin', 'rb').read()
            relocs = subprocess.run(['arm-none-eabi-objdump', '-r', '-j', '.text', o], capture_output=True, text=True).stdout
            mask = bytearray(b'\xff' * len(text))
            for r in re.finditer(r'^([0-9a-f]{8}) (R_ARM_\w+)', relocs, re.M):
                at, n = int(r.group(1), 16), (4 if r.group(2) in ('R_ARM_ABS32', 'R_ARM_PC24', 'R_ARM_THM_CALL',
                                                                  'R_ARM_THM_PC22', 'R_ARM_CALL') else 2)
                mask[at:at + n] = b'\0' * n
            for line in syms.split('\n'):
                p = line.split()
                if len(p) == 4 and p[2] in 'Tt' and not p[3].startswith('$'):
                    a, size = int(p[0], 16), int(p[1], 16)
                    if size >= 8:  # tiny ones (a bx lr) match anywhere
                        out.append((p[3], text[a & ~1:(a & ~1) + size], bytes(mask[a & ~1:(a & ~1) + size])))
    return out


def find(rom, code, mask, lo=0, hi=0x80000):
    """offsets in rom[lo:hi] where code matches under mask"""
    hits, key = [], next((k for k in range(len(code)) if mask[k] == 0xFF), None)
    if key is None:
        return hits
    start = lo
    while True:
        k = rom.find(code[key:key + 1], start + key, hi)
        if k < 0:
            return hits
        at = k - key
        if at % 2 == 0 and all(m == 0 or rom[at + i] == c for i, (c, m) in enumerate(zip(code, mask))):
            hits.append(at)
        start = at + 1


def main():
    rom = open('baserom.gba', 'rb').read()
    found = {}
    for archive in [a for a in sys.argv[1:] if not a.startswith('--')]:
        for name, code, mask in functions(archive):
            # identical bodies (__eqdf2, __nedf2...): each name takes the next copy not named yet, in library order
            free = [at for at in find(rom, code, mask) if ROM + at not in found]
            if free:
                found[ROM + free[0]] = name
    seen = set()
    for a in sorted(found):  # static functions of different objects can share a name (_fpadd_parts): made unique
        if found[a] in seen:
            found[a] = f'{found[a]}_{a:08X}'
        seen.add(found[a])
    for a, n in sorted(found.items()):
        print(f'{a:08X} {n}')
    print(f'{len(found)} library functions found')
    if '--write' in sys.argv:
        lines = open('symbols.txt').read().split('\n')
        out = []
        for line in lines:
            p = line.split()
            if len(p) >= 4 and not line.startswith('#') and int(p[0], 16) in found and p[3] in ('thumb', 'arm'):
                p[1] = found[int(p[0], 16)]
                line = ' '.join(p)
            out.append(line)
        open('symbols.txt', 'w', newline='\n').write('\n'.join(out))
        known = {line.split()[0] for line in open('groups.txt')} if __import__('os').path.exists('groups.txt') else set()
        with open('groups.txt', 'a', newline='\n') as f:
            for n in sorted(set(found.values()) - known):
                f.write(f'{n} lib\n')
        print('symbols.txt and groups.txt updated')


if __name__ == '__main__':
    main()
