"""What the emulator ran (a coverage file from our patched mGBA: ROM 16 MB, IWRAM 32 KB, EWRAM 256 KB; 1 Thumb,
2 ARM per executed address; then the opcodes run from IWRAM and EWRAM) against what tools/disasm.py found: executed code it misses, and code run from RAM
mapped back to the ROM bytes it was copied from.

The trace: mGBA (github.com/mgba-emu/mgba, 02b16a3) with tools/mgba-coverage.patch, its headless perf tool:
  cmake .. -DBUILD_QT=OFF -DBUILD_SDL=OFF -DBUILD_PERF=ON (+ the optional libraries off); make mgba-perf
  MGBA_COVERAGE=cov.bin ./mgba-perf -N -S 1200 baserom.gba   (20 game minutes untouched: title and attract demos)
The patch also gives the perf tool scripted input (MGBA_INPUT: "first last A+RIGHT" lines), screenshots and RAM dumps
every MGBA_EVERY frames (MGBA_SHOTS, MGBA_RAMDUMP: directories) and a watch of a RAM range (MGBA_WATCH="lo hi file":
tools/watch.py).

usage (WSL): python3 tools/coverage.py baserom.gba cov1.bin [cov2.bin ...]   (runs merged; RAM code from the first)
-> trace_seeds.txt (tools/disasm.py's extra entry points)
"""
import sys

sys.path.insert(0, __import__('os').path.dirname(__file__))
import disasm  # noqa: E402

ROM = disasm.ROM


def load(paths):
    rom, iw, ew = bytearray(0x1000000), bytearray(0x8000), bytearray(0x40000)
    for p in paths:
        d = open(p, 'rb').read()
        for dst, a, n in ((rom, 0, 0x1000000), (iw, 0x1000000, 0x8000), (ew, 0x1008000, 0x40000)):
            for k, v in enumerate(d[a:a + n]):
                if v:
                    dst[k] |= v
    return rom, iw, ew


def runs(cov, gap=8):
    """executed ranges: [(start, end, mode)], an instruction covering its 2 (Thumb) or 4 (ARM) bytes, ranges less
    than `gap` bytes apart merged (an untaken branch, a skipped instruction)"""
    out = []
    for k, v in enumerate(cov):
        if not v:
            continue
        e = k + (2 if v & 1 else 4)
        if out and k - out[-1][1] < gap and out[-1][2] == v:
            out[-1][1] = max(out[-1][1], e)
        else:
            out.append([k, e, v])
    return out


def ram_source(rom_bytes, ram, lo, hi):
    """the ROM offset whose bytes equal ram[lo:hi] (the copy's source), or None"""
    k = rom_bytes.find(bytes(ram[lo:hi]))
    return k if k >= 0 else None


def main():
    disasm.load(sys.argv[1])
    rom_cov, iw, ew = load(sys.argv[2:])
    funcs = disasm.run()
    code = set()
    for t, insns, _ in funcs.values():
        for a, n in insns.items():
            code.update(range(a - ROM, a - ROM + n))
    ex = [k for k in range(len(rom_cov)) if rom_cov[k]]
    missed = bytearray(len(rom_cov))
    for k in ex:
        if k not in code:
            missed[k] = rom_cov[k]
    print(f'ROM: {len(ex)} instructions executed; disasm found {len(code)} code bytes')
    m = runs(missed)
    print(f'executed but not found by disasm: {sum(1 for v in missed if v)} instructions in {len(m)} ranges')
    for s, e, v in m[:30]:
        print(f'   {ROM + s:08X}..{ROM + e:08X} {"thumb" if v & 1 else "arm"}')
    seeds = [(ROM + s, 'thumb' if v & 1 else 'arm') for s, e, v in m]
    # code run from RAM: copied from the ROM (crt0, the sound mixer): where from, by the opcodes it ran
    d = open(sys.argv[2], 'rb').read()
    ram = {0x03000000: d[0x1048000:0x1050000], 0x02000000: d[0x1050000:0x1090000]}
    for name, base, cov in (('IWRAM', 0x03000000, iw), ('EWRAM', 0x02000000, ew)):
        for s, e, v in runs(cov):
            src = disasm.b.find(ram[base][s:e]) if e - s >= 16 else -1
            where = f' = ROM {ROM + src:08X}' if src >= 0 else ''
            print(f'{name} {base + s:08X}..{base + e:08X} {"thumb" if v & 1 else "arm"}: {e - s} bytes{where}')
            if src >= 0:
                seeds.append((ROM + src, 'thumb' if v & 1 else 'arm'))
    with open('trace_seeds.txt', 'w', newline='\n') as f:
        f.write('# executed code tools/disasm.py does not reach by itself (tools/coverage.py): address mode\n')
        f.write(''.join(f'{a:08X} {k}\n' for a, k in sorted(set(seeds))))
    print(f'trace_seeds.txt: {len(set(seeds))} seeds')


if __name__ == '__main__':
    main()
