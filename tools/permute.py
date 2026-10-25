"""decomp-permuter (github.com/simonlindholm/decomp-permuter, arm32) on a function whose C does not match yet: sets up
build/permute/<function>/ (base.c: its source preprocessed; target.o: the ROM's bytes of the function; compile.sh:
agbcc with the game's flags) and runs it until it finds a match or --time seconds pass.

usage (WSL, repo root): python3 tools/permute.py <function> [src/file.c] [--time 300]
then: the best candidate is in build/permute/<function>/output-*/source.c; tools/check.py has the last word.
"""
import os
import subprocess
import sys

sys.path.insert(0, os.path.dirname(__file__))
import check  # noqa: E402

PERMUTER = os.environ.get('PERMUTER', '/root/decomp-permuter/permuter.py')


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    seconds = int(sys.argv[sys.argv.index('--time') + 1]) if '--time' in sys.argv else 300
    name = args[0]
    syms = check.symbols()
    src = args[1] if len(args) > 1 else check.source_of(name)
    addr, size, kind = syms[name]
    d = os.path.join('build', 'permute', name)
    os.makedirs(d, exist_ok=True)
    open(os.path.join(d, 'base.c'), 'w').write(check.run(['cpp', '-nostdinc', '-undef', '-P', '-Iinclude', src]))
    mode = '.thumb\n.thumb_func' if kind == 'thumb' else '.arm'
    open(os.path.join(d, 'target.s'), 'w').write(
        f'{mode}\n.global {name}\n{name}:\n.incbin "{os.path.abspath("baserom.gba")}", {addr - check.ROM:#x}, {size:#x}\n')
    check.run(['arm-none-eabi-as', '-mthumb-interwork', os.path.join(d, 'target.s'), '-o', os.path.join(d, 'target.o')])
    cc = os.path.join(d, 'compile.sh')
    open(cc, 'w').write('#!/bin/sh\n# usage: compile.sh in.c -o out.o (decomp-permuter)\n'
                        f'{check.AGBCC} {" ".join(check.FLAGS)} -o "$3.s" "$1" && '
                        'arm-none-eabi-as -mcpu=arm7tdmi -mthumb-interwork "$3.s" -o "$3"\n')
    os.chmod(cc, 0o755)
    # no statement removal/insertion or condition rewrites: those "improve" the score by changing behaviour
    open(os.path.join(d, 'settings.toml'), 'w').write(f'func_name = "{name}"\ncompiler_type = "gcc"\n[weight_overrides]\n'
                                                       'perm_remove_ast = 0\nperm_ins_block = 0\nperm_condition = 0\n')
    log = os.path.join(d, 'permuter.log')  # its progress line is megabytes: kept there, the improvements shown
    with open(log, 'w') as f:
        subprocess.run(['timeout', str(seconds), 'python3', PERMUTER, d, '-j8', '--stop-on-zero', '--best-only'],
                       stdout=f, stderr=subprocess.STDOUT)
    best = [line for line in open(log, errors='replace').read().replace('\r', '\n').split('\n')
            if 'base score' in line or 'new best' in line or 'wrote to' in line]
    print('\n'.join(best[-6:]) or f'nothing: see {log}')
    return 0 if any('output-0-' in line for line in best) else 1


if __name__ == '__main__':
    sys.exit(main())
