"""Matches without anyone writing C: each not-yet-decompiled function's Ghidra draft (build/drafts/, `make drafts`)
with its types and names translated mechanically, compiled and compared like check.py. The ones that come out
byte-identical are written to src/<group>/<function>.c; the rest are left for a person (or an agent).

usage (WSL repo root): python3 tools/autodraft.py [--write] [function...]   (default: every function not in src/)
"""
import glob
import os
import re
import struct
import sys
import tempfile

sys.path.insert(0, os.path.dirname(__file__))
import check  # noqa: E402

TYPES = [(r'\bundefined4\b|\buint\b', 'u32'), (r'\bundefined2\b|\bushort\b', 'u16'),
         (r'\bundefined1\b|\bundefined\b|\bbyte\b|\buchar\b|\bbool\b', 'u8'),
         (r'\bint\b', 's32'), (r'\bshort\b', 's16'), (r'\bchar\b', 's8')]
rom = open('baserom.gba', 'rb').read()


def word(a):
    return struct.unpack_from('<I', rom, a - check.ROM)[0]


def translate(src, name, syms, dtype='u32'):
    """-> C for agbcc, or None when the draft uses something this does not handle"""
    if name not in src:
        return None
    # harmless notes; in_lr is Ghidra's view of the return address (`return in_lr;` = a void function)
    src = re.sub(r'/\* WARNING: (Globals starting|Removing unreachable)[^*]*\*/\n', '', src)
    src = re.sub(r'\n\s*undefined4 in_lr;', '', src)
    if 'return in_lr;' in src:
        src = src.replace('return in_lr;', 'return;')
        src = re.sub(rf'^\w+(\s*\*)?\s+({name}\s*\()', r'void \2', src, flags=re.M)
    if re.search(r'\bFUN_|code\s*\*|\(\*\*|longlong|float|double|halt_baddata|'
                 r'WARNING|\bin_\w+|unaff_|extraout|CONCAT|SUB\d|ZEXT|SEXT|software_interrupt', src):
        return None
    out = src
    for pat, rep in TYPES:
        out = re.sub(pat, rep, out)
    externs = []
    # a global used directly: _DAT_/_UNK_ are word accesses, DAT_ of a size Ghidra's draft does not say (dtype)
    for ref, under, a in sorted(set(re.findall(r'\b((_?)(?:DAT|UNK)_([0-9a-fA-F]{8}))\b', out))):
        v = int(a, 16)
        if not (0x02000000 <= v < 0x0A000000):
            return None
        t = 'u32' if under else dtype
        externs.append(f'extern {t} gUnk_{v:08X};')
        syms.setdefault(f'gUnk_{v:08X}', (v, 0, 'data'))
        out = re.sub(rf'\b{ref}\b', f'gUnk_{v:08X}', out)
    # PTR_DAT_<pool> / puRam<pool> etc.: the address stored in a literal pool word, i.e. a global
    for ref, p1, p2 in sorted(set(re.findall(r'\b(PTR_\w*?_([0-9a-f]{8})|[a-z]*Ram([0-9a-fA-F]{8}))\b', out)), key=str):
        pool = int(p1 or p2, 16)
        if not (check.ROM <= pool < check.ROM + len(rom)):
            return None
        v = word(pool)
        if 0x08000000 <= v < 0x0A000000 and v & 1 and f'sub_{v - 1:08X}' in syms:  # a Thumb function pointer
            out = re.sub(rf'\b{ref}\b', f'sub_{v - 1:08X}', out)
            externs.append(f'void sub_{v - 1:08X}();')
            continue
        if not (0x02000000 <= v < 0x0A000000):
            return None
        if by_addr(syms).get(v):  # an ARM function's address (code copied or called through a pointer)
            out = re.sub(rf'\b{ref}\b', by_addr(syms)[v], out)
            externs.append(f'extern u8 {by_addr(syms)[v]}[];')
            continue
        externs.append(f'extern u8 gUnk_{v:08X}[];')
        syms.setdefault(f'gUnk_{v:08X}', (v, 0, 'data'))  # for the link; --write adds it to symbols.txt
        out = re.sub(rf'\b{ref}\b', f'gUnk_{v:08X}', out)
    out = re.sub(r'\btrue\b', '1', re.sub(r'\bfalse\b', '0', out))
    out = via_calls(out, syms)
    if out is None:
        return None
    for f in set(re.findall(r'\bsub_([0-9A-F]{8})\b', out)):  # Ghidra's sub_ADDR for a function we named
        real = by_addr(syms).get(int(f, 16))
        if real and real != f'sub_{f}':
            out = re.sub(rf'\bsub_{f}\b', real, out)
            externs.append(f's32 {real}();')
    protos = [f's32 {f}();' for f in sorted(set(re.findall(r'\b(sub_[0-9A-F]{8})\s*\(', out))) if f != name]
    return '#include "global.h"\n\n' + '\n'.join(externs + protos) + '\n\n' + out.strip() + '\n'


_BY_ADDR = {}


def by_addr(syms):
    if not _BY_ADDR:
        _BY_ADDR.update({a: n for n, (a, s, k) in syms.items() if k in ('thumb', 'arm')})
    return _BY_ADDR


def via_calls(out, syms):
    """`_call_via_rN(args..., f)` (Ghidra: the veneer's address as sub_) -> `((s32 (*)())f)(args...)`: an indirect
    call; the pointer is the N-th argument, the ones before it are the call's. None if it cannot be rewritten."""
    via = {a: int(n[-1]) for a, n in by_addr(syms).items() if n.startswith('_call_via_r')}
    while True:
        m = next((m for m in re.finditer(r'\b(?:sub_([0-9A-F]{8})|_call_via_r\d)\s*\(', out)
                  if m.group(1) and int(m.group(1), 16) in via), None)
        if not m:
            return out
        n = via[int(m.group(1), 16)]
        depth, i, args, start = 1, m.end(), [], m.end()
        while depth:
            if i >= len(out):
                return None
            ch = out[i]
            if ch in '([':
                depth += 1
            elif ch in ')]':
                depth -= 1
            if (ch == ',' and depth == 1) or depth == 0:
                args.append(out[start:i].strip())
                start = i + 1
            i += 1
        if n >= len(args) or n == 0:
            return None
        call = f'((s32 (*)())({args[n]}))({", ".join(args[:n])})'
        out = out[:m.start()] + call + out[i:]


def done():
    have = set()
    for p in glob.glob('src/**/*.c', recursive=True):
        if 'nonmatching' not in p:
            have |= set(re.findall(r'^\w[\w\s\*]*?\b(sub_[0-9A-F]{8})\s*\(', open(p).read(), re.M))
    return have


def main():
    write = '--write' in sys.argv
    names = [a for a in sys.argv[1:] if not a.startswith('-')]
    syms = check.symbols()
    group = dict(l.split()[:2] for l in open('groups.txt') if l.strip() and not l.startswith('#') and len(l.split()) > 1)
    if not names:
        have = done()
        names = [n for n, (a, s, k) in sorted(syms.items(), key=lambda x: x[1][0])
                 if k == 'thumb' and n.startswith('sub_') and n not in have]
    tried = matched = 0
    for name in names:
        draft = f'build/drafts/{name}.c'
        if not os.path.exists(draft):
            continue
        addr, size, _ = syms[name]
        text = open(draft).read()
        c = translate(text, name, syms)
        if c is None:
            continue
        tried += 1
        for dtype in ('u32', 'u16', 'u8', 's16', 's8') if 'DAT_' in text else ('u32',):
            c = translate(text, name, syms, dtype)
            with tempfile.TemporaryDirectory() as tmp:
                f = os.path.join(tmp, f'{name}.c')
                open(f, 'w').write(c)
                try:
                    ours = check.build(f, name, syms, tmp)
                except SystemExit as e:
                    if '-v' in sys.argv:
                        print(name, str(e).splitlines()[1:2])
                    ours = None
            if ours == rom[addr - check.ROM:addr - check.ROM + size]:
                break
        else:
            continue
        matched += 1
        print(f'{name}: OK')
        if write:
            d = 'src/auto'  # hand-written C from an agent replaces these (merge)
            os.makedirs(d, exist_ok=True)
            open(f'{d}/{name}.c', 'w').write(c)
            new = set(re.findall(r'\bgUnk_([0-9A-F]{8})\b', c)) - {n[5:] for n in check.symbols()}
            with open('symbols.txt', 'a') as sf:
                sf.writelines(f'{a} gUnk_{a} 0 data\n' for a in sorted(new))
    print(f'{matched} matched of {tried} translatable drafts ({len(names)} functions)')


if __name__ == '__main__':
    main()
