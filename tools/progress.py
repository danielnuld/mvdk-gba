"""How much is decompiled: the functions of symbols.txt defined in src/*.c (the build's md5 keeps them matching), by
count and by bytes, overall and per group (groups.txt: `function group` per line; player, enemies, level, ui, sound,
lib...). usage: python3 tools/progress.py"""
import collections
import glob
import re


def state():
    """-> (functions {name: size}, done {names}, group {name: group})"""
    funcs = {}
    for line in open('symbols.txt'):
        if line.strip() and not line.startswith('#'):
            a, name, size, kind = line.split()[:4]
            if kind in ('thumb', 'arm'):
                funcs[name] = int(size, 16)
    done = set()
    for p in glob.glob('src/**/*.c', recursive=True):
        if 'nonmatching' in p:  # C kept while it does not match yet: not decompiled
            continue
        # definitions: a name, its parameters, then a body (not a prototype's ';')
        done |= {m for m in re.findall(r'^\w[\w\s\*]*?\b(\w+)\s*\([^)]*\)\s*(?:\{.*)?$', open(p).read(), re.M)
                 if m in funcs}
    group = collections.defaultdict(lambda: 'other')
    try:
        for line in open('groups.txt'):
            if line.strip() and not line.startswith('#'):
                name, g = line.split()[:2]
                group[name] = g
    except FileNotFoundError:
        pass
    done |= {n for n in funcs if group[n] == 'lib'}  # libgcc/libc, found by tools/libmatch.py: their sources are public
    done |= {n for n in funcs if group[n] == 'asm'}  # hand-written assembly: the disassembly in rom.s is the source
    return funcs, done, group


def main():
    funcs, done, group = state()
    rows = collections.defaultdict(lambda: [0, 0, 0, 0])  # functions done, total, bytes done, total
    for name, size in funcs.items():
        for key in ('all', group[name]):
            r = rows[key]
            r[1] += 1
            r[3] += size
            if name in done:
                r[0] += 1
                r[2] += size
    for key in ['all'] + sorted(k for k in rows if k != 'all'):
        f, ft, b, bt = rows[key]
        print(f'{key:8} {f:5}/{ft:<5} functions {100 * f / ft:6.2f} %   {b:7}/{bt:<7} bytes {100 * b / bt:6.2f} %')


if __name__ == '__main__':
    main()
