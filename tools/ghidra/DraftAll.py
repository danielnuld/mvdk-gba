# Ghidra headless script (Jython): a C draft of every function of symbols.txt, into <outdir>/<name>.c.
# The ROM is imported raw at 0x08000000 as ARMv4T (tools/draft.sh); here: the GBA's RAM and I/O as blocks (so
# globals resolve), each function in its mode (TMode) and with its symbols.txt name, data symbols as labels, then
# Ghidra's decompiler on each. Drafts start the C, they are not the C: tools/check.py has the last word.
# @category mvdk
import os

from ghidra.app.decompiler import DecompInterface
from ghidra.program.model.data import PointerDataType
from ghidra.program.model.listing import FlowOverride
from ghidra.program.model.symbol import SourceType
from ghidra.util.task import ConsoleTaskMonitor
from java.math import BigInteger

args = getScriptArgs()
symbols, outdir = args[0], args[1]
if not os.path.isdir(outdir):
    os.makedirs(outdir)

mem = currentProgram.getMemory()
space = currentProgram.getAddressFactory().getDefaultAddressSpace()
for name, base, size in (('EWRAM', 0x02000000, 0x40000), ('IWRAM', 0x03000000, 0x8000), ('IO', 0x04000000, 0x400)):
    if mem.getBlock(space.getAddress(base)) is None:
        mem.createUninitializedBlock(name, space.getAddress(base), size, False)

funcs, data = [], []
for line in open(symbols):
    if line.strip() and not line.startswith('#'):
        a, name, size, kind = line.split()[:4]
        (funcs if kind in ('thumb', 'arm') else data).append((int(a, 16), name, int(size, 16), kind))

tmode = currentProgram.getProgramContext().getRegister('TMode')
for a, name, size, kind in data:
    createLabel(toAddr(a), name, True, SourceType.USER_DEFINED)
for a, name, size, kind in funcs:
    start, end = toAddr(a), toAddr(a + max(size, 2) - 1)
    currentProgram.getProgramContext().setValue(tmode, start, end, BigInteger.ONE if kind == 'thumb' else BigInteger.ZERO)
for a, name, size, kind in funcs:
    disassemble(toAddr(a))
    f = getFunctionAt(toAddr(a)) or createFunction(toAddr(a), name)
    if f is not None:
        f.setName(name, SourceType.USER_DEFINED)
# agbcc returns with `pop {r0}; bx r0` (Thumb interworking): a return, not an indirect jump; literal pool words
# loaded by `ldr rX, [pc, #n]` that point into memory: pointers (the draft then names the global)
prev = None
for ins in currentProgram.getListing().getInstructions(True):
    if ins.getMnemonicString() == 'ldr':
        for ref in ins.getReferencesFrom():
            pool = ref.getToAddress()
            if pool.getOffset() >= 0x08000000 and getDataAt(pool) is None and getInstructionAt(pool) is None:
                v = getInt(pool) & 0xFFFFFFFF
                if 0x02000000 <= v < 0x0A000000:
                    try:
                        createData(pool, PointerDataType())
                    except:  # noqa: E722 (Java exceptions too: a pool word already taken for code)
                        pass
    if ins.getMnemonicString() == 'bx' and prev is not None and prev.getMnemonicString() == 'pop' and \
            str(ins.getOpObjects(0)[0]) != 'lr':
        ins.setFlowOverride(FlowOverride.RETURN)
    prev = ins

dec = DecompInterface()
dec.openProgram(currentProgram)
mon = ConsoleTaskMonitor()
n = 0
for a, name, size, kind in funcs:
    f = getFunctionAt(toAddr(a))
    if f is None:
        continue
    r = dec.decompileFunction(f, 60, mon)
    if r.decompileCompleted():
        open(os.path.join(outdir, name + '.c'), 'w').write(r.getDecompiledFunction().getC())
        n += 1
print('drafts: %d of %d functions' % (n, len(funcs)))
