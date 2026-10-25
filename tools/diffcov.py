"""Functions that run only when something happens: instructions executed in run B and never in run A (two coverage
files of our patched mGBA, same boot and menus; e.g. A Mario standing in 1-1, B playing it). Per function of
symbols.txt: its B-only instructions and the share of them in it. usage: python3 tools/diffcov.py A.bin B.bin
"""
import collections
import sys


def main():
    a = open(sys.argv[1], 'rb').read(0x1000000)
    b = open(sys.argv[2], 'rb').read(0x1000000)
    count = collections.Counter()
    funcs = []
    for line in open('symbols.txt'):
        if line.strip() and not line.startswith('#'):
            addr, name, size, kind = line.split()[:4]
            if kind in ('thumb', 'arm'):
                funcs.append((int(addr, 16) - 0x08000000, int(size, 16), name))
    for off, size, name in funcs:
        only = sum(1 for k in range(off, off + size) if b[k] and not a[k])
        if only:
            count[name] = (only, sum(1 for k in range(off, off + size) if b[k]))
    for name, (only, ran) in sorted(count.items(), key=lambda x: -x[1][0]):
        print(f'{name} {only} new of {ran} run')


if __name__ == '__main__':
    main()
