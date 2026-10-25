"""The next functions to decompile: not in src/ yet, from the highest-priority group (groups.txt; player, enemies,
level, then the rest), smallest first; each with its assembly (build/rom.s) and Ghidra's draft (build/drafts/).

usage (WSL, repo root, after make and make drafts): python3 tools/next.py [count] [group]
"""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(__file__))
import progress  # noqa: E402

ORDER = ['player', 'enemies', 'level', 'other']


def main():
    n = int(sys.argv[1]) if len(sys.argv) > 1 else 10
    want = sys.argv[2] if len(sys.argv) > 2 else None
    funcs, done, group = progress.state()
    left = [f for f in funcs if f not in done and group[f] != 'lib' and (want is None or group[f] == want)]
    left.sort(key=lambda f: (ORDER.index(group[f]) if group[f] in ORDER else len(ORDER), funcs[f]))
    asm = open('build/rom.s').read() if os.path.exists('build/rom.s') else ''
    for f in left[:n]:
        print(f'===== {f} ({funcs[f]} bytes, {group[f]})')
        m = re.search(rf'^{f}:\n(.*?)(?=^\s*\.(thumb|arm)\n|\Z)', asm, re.M | re.S)
        print(m.group(1).rstrip() if m else '(no assembly: make first)')
        d = f'build/drafts/{f}.c'
        print('--- draft\n' + (open(d).read().strip() if os.path.exists(d) else '(no draft: make drafts)'))


if __name__ == '__main__':
    main()
