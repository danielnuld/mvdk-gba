"""Which functions read and write a RAM range, from our patched mGBA's watch (tools/mgba-watch.patch:
MGBA_WATCH="lo hi file": lines `pc offset size r|w`): per function of symbols.txt, the offsets it touches.

usage: python3 tools/watch.py watch.txt [--writes OFFSET] [--base HEX]
  --writes OFFSET: only the functions that write that offset (hex, from the range's start), and all they touch
  --base HEX: offsets shown relative to that address instead (a struct's start)
"""
import bisect
import collections
import sys


def functions():
    out = []
    for line in open('symbols.txt'):
        if line.strip() and not line.startswith('#'):
            a, name, size, kind = line.split()[:4]
            if kind in ('thumb', 'arm'):
                out.append((int(a, 16), int(size, 16), name))
    return sorted(out)


def owner(funcs, starts, pc):
    k = bisect.bisect_right(starts, pc) - 1
    if k >= 0 and funcs[k][0] <= pc < funcs[k][0] + funcs[k][1]:
        return funcs[k][2]
    return f'?{pc:08X}'  # BIOS, RAM code, or outside a known function


def main():
    args = sys.argv[1:]
    path = args[0]
    lo = int(args[args.index('--lo') + 1], 16) if '--lo' in args else 0
    shift = int(args[args.index('--base') + 1], 16) - lo if '--base' in args else 0
    funcs = functions()
    starts = [f[0] for f in funcs]
    touch = collections.defaultdict(set)
    for line in open(path):
        pc, off, size, rw = line.split()
        touch[owner(funcs, starts, int(pc, 16))].add((int(off, 16) - shift, int(size), rw))
    only = int(args[args.index('--writes') + 1], 16) - shift if '--writes' in args else None
    for name in sorted(touch, key=lambda n: -len(touch[n])):
        t = touch[name]
        if only is not None and (only, 4, 'w') not in t and not any(o == only and rw == 'w' for o, _, rw in t):
            continue
        fields = ' '.join(f'{o:+X}{"w" if rw == "w" else ""}:{s}' for o, s, rw in sorted(t))
        print(f'{name}: {len(t)}  {fields[:400]}')


if __name__ == '__main__':
    main()
