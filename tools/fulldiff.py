"""Whole-function diff, ROM vs our C (check.py stops at the first difference): capstone with skipdata, then difflib.
usage (WSL repo root): python3 tools/fulldiff.py <func> [file.c]   (default src/player/<func>.c)"""
import sys, tempfile, difflib, re
sys.path.insert(0, 'tools')
import check, capstone
name = sys.argv[1]
src = sys.argv[2] if len(sys.argv) > 2 else f'src/player/{name}.c'
syms = check.symbols()
addr, size, kind = syms[name]
rom = open('baserom.gba', 'rb').read()[addr - check.ROM:addr - check.ROM + size]
with tempfile.TemporaryDirectory() as tmp:
    ours = check.build(src, name, syms, tmp)
md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB)
md.skipdata = True
def dis(b):
    return [re.sub(r'#0x[0-9a-f]{6,}', '<a>', f'{i.mnemonic} {i.op_str}') for i in md.disasm(b, addr)]
a, b = dis(rom), dis(ours)
for l in difflib.unified_diff(a, b, 'rom', 'ours', n=2, lineterm=''):
    print(l)
if a == b and rom != ours:  # targets are normalised to <a> above: the difference is a branch target or pool value
    print('instructions equal, bytes differ at:', ', '.join(f'{addr + i:08X}' for i in range(min(len(rom), len(ours)))
                                                         if rom[i] != ours[i])[:200], f'(sizes {len(rom)} / {len(ours)})')
