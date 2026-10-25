"""Our own code/data separation for the ROM: recursive descent from the cartridge entry (capstone only decodes
instructions; the control-flow analysis is ours). Follows B/BL, BX to a pointer just loaded from a literal pool,
Thumb jump tables (agbcc's `ldr rT, =table ... mov pc, rN` after `cmp rI, #n`), and Thumb function pointers (odd
words pointing at code) found in literal pools and in data. Everything it does not reach stays data.

usage (WSL, capstone): python3 tools/disasm.py [baserom.gba]  -> coverage report; symbols.txt with --write
"""
import struct
import sys

import capstone

ROM = 0x08000000
CODE_END = ROM + 0x80000  # measured: the functions' prologues sit in the first 512 KB (docs: design.md, Context)

b = b''  # the ROM: load()


def load(path='baserom.gba'):
    global b
    b = open(path, 'rb').read()


arm = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_ARM)
thumb = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB)
arm.detail = thumb.detail = True


def word(addr):
    return struct.unpack_from('<I', b, addr - ROM)[0]


def in_rom(addr):
    return ROM <= addr < ROM + len(b)


def one(addr, is_thumb):
    """the instruction at addr, or None (undecodable, or ARMv5+ that the GBA's ARMv4T lacks)"""
    md = thumb if is_thumb else arm
    for i in md.disasm(b[addr - ROM:addr - ROM + 4], addr, 1):
        if i.mnemonic in ('blx', 'movw', 'movt', 'clz', 'cbz', 'cbnz', 'it') or i.mnemonic.startswith('it'):
            return None
        return i
    return None


def reg_name(i, op):
    return i.reg_name(op.reg)


def analyse(entry, is_thumb):
    """-> (instructions {addr: size}, pools {addr}, calls [(target, thumb)], ok)"""
    insns, pools, calls = {}, set(), []
    work, cmp_at = [entry], {}  # cmp_at: a block's entry -> the cmp before the branch to it (jump table bounds)
    while work:
        pc = work.pop()
        last_lit = {}  # register -> value loaded from a literal pool in this block
        cmp_n = cmp_at.get(pc)
        prev_bl = None
        while in_rom(pc) and pc not in insns:
            # agbcc never emits 0x0000 (its nop is mov r8, r8): after a bl, padding or a pool means the bl jumped
            data_next = is_thumb and (b[pc - ROM] | b[pc - ROM + 1]) == 0 or (pc & ~3) in pools
            i = None if data_next and prev_bl is not None else one(pc, is_thumb)
            if i is None:
                if prev_bl is not None:  # agbcc's long jump inside a big function: a bl with its pool after it
                    calls.remove((prev_bl, is_thumb))
                    work.append(prev_bl)
                    break
                return insns, pools, calls, False
            prev_bl = None
            insns[pc] = i.size
            m, ops = i.mnemonic, i.operands
            nxt = pc + i.size
            # literal loads: ldr rX, [pc, #imm]
            if m.startswith('ldr') and len(ops) == 2 and ops[1].type == capstone.arm.ARM_OP_MEM and \
                    i.reg_name(ops[1].mem.base) == 'pc':
                a = ((pc + 4) & ~3 if is_thumb else pc + 8) + ops[1].mem.disp
                if in_rom(a) and m in ('ldr',):
                    pools.add(a)
                    last_lit[reg_name(i, ops[0])] = word(a)
            if not is_thumb and m == 'add' and len(ops) == 3 and reg_name(i, ops[1]) == 'pc' and                     ops[2].type == capstone.arm.ARM_OP_IMM:  # adr: an ARM handler's address (crt0's interrupt vector)
                calls.append((pc + 8 + ops[2].imm, False))
            if m == 'cmp' and len(ops) == 2 and ops[1].type == capstone.arm.ARM_OP_IMM:
                cmp_n = ops[1].imm
            if m == 'bl':
                calls.append((ops[0].imm, is_thumb))
                prev_bl = ops[0].imm
                pc = nxt
                continue
            if m == 'b' or (m.startswith('b') and len(m) == 3 and m[1:] in capstone_conds):
                tgt = ops[0].imm
                if in_rom(tgt):
                    work.append(tgt)
                    if cmp_n is not None:
                        cmp_at[tgt] = cmp_n
                if m == 'b':
                    break
                pc = nxt
                continue
            if m == 'bx':
                r = reg_name(i, ops[0])
                if r != 'lr' and r in last_lit and in_rom(last_lit[r] & ~1):
                    calls.append((last_lit[r] & ~1, bool(last_lit[r] & 1)))
                break
            if m == 'mov' and len(ops) == 2 and reg_name(i, ops[0]) == 'pc':
                # a jump table: the table's address loaded from a pool, its size from the last cmp
                tables = [v for v in last_lit.values() if in_rom(v) and not v & 3]
                if is_thumb and tables and cmp_n is not None:
                    t = tables[-1]
                    for k in range(cmp_n + 1):
                        pools.add(t + 4 * k)
                        tgt = word(t + 4 * k)
                        if in_rom(tgt):
                            work.append(tgt & ~1)
                break
            if m in ('pop', 'ldm', 'ldmia', 'ldmfd') and any(
                    op.type == capstone.arm.ARM_OP_REG and reg_name(i, op) == 'pc' for op in ops):
                break
            if m in ('mov', 'add', 'sub') and ops and ops[0].type == capstone.arm.ARM_OP_REG and \
                    reg_name(i, ops[0]) == 'pc':
                break
            if m in ('swi', 'svc') or m.startswith('udf'):
                pc = nxt
                continue
            pc = nxt
    return insns, pools, calls, True


capstone_conds = {'eq', 'ne', 'cs', 'hs', 'cc', 'lo', 'mi', 'pl', 'vs', 'vc', 'hi', 'ls', 'ge', 'lt', 'gt', 'le'}


def run():
    funcs = {}  # entry -> (thumb, insns, pools)
    work = [(word(ROM) and ROM, False)]  # the cartridge entry: an ARM branch
    seen = set()

    def add(addr, t):
        if (addr, t) not in seen and in_rom(addr):
            seen.add((addr, t))
            work.append((addr, t))

    try:  # what the emulator ran that the analysis does not reach (tools/coverage.py)
        for line in open('trace_seeds.txt'):
            if line.strip() and not line.startswith('#'):
                a, k = line.split()[:2]
                add(int(a, 16), k == 'thumb')
    except FileNotFoundError:
        pass

    while True:
        while work:
            e, t = work.pop()
            insns, pools, calls, ok = analyse(e, t)
            if not ok and (e, t) != (ROM, False):
                continue  # not code after all
            funcs[e] = (t, insns, pools)
            for c, ct in calls:
                add(c, ct)
        # Thumb function pointers in data: odd words pointing at a push {.., lr} in the code region
        code = {a for _, i, _ in funcs.values() for a in i}
        found = 0
        for off in range(0, len(b) - 3, 4):
            v = struct.unpack_from('<I', b, off)[0]
            if v & 1 and ROM <= v < CODE_END and (v - 1, True) not in seen and ROM + off not in code and \
                    b[v - 1 - ROM + 1] == 0xB5:
                add(v - 1, True)
                found += 1
        if not found:  # last: any Thumb prologue left in the code region (islands only reached through RAM tables)
            for off in range(0, CODE_END - ROM, 2):
                if b[off + 1] == 0xB5 and (ROM + off, True) not in seen and ROM + off not in code:
                    add(ROM + off, True)
                    found += 1
        if not found:  # ARM: stmfd sp!, {.., lr}, and whatever follows an ARM function (code copied to IWRAM and run
            # from there: no ROM pointer reaches it)
            ends = [max(a + n for a, n in i.items()) for t, i, _ in funcs.values() if not t and i]
            for off in list(range(0, CODE_END - ROM, 4)):
                w = word(ROM + off)
                a = ROM + off
                if a in code or (a, False) in seen or w >> 28 != 0xE:
                    continue
                if w & 0xFFFF4000 == 0xE92D4000 or a in ends:
                    add(a, False)
                    found += 1
        if not found:
            break
    # a "function" inside another one's instructions without a prologue of its own is a block of that one (the
    # target of agbcc's long bl jump, a shared epilogue): folded back
    owner = {}
    for e in sorted(funcs, key=lambda e: -len(funcs[e][1])):
        for a in funcs[e][1]:
            owner.setdefault(a, e)
    for e in list(funcs):
        t = funcs[e][0]
        prologue = b[e - ROM + 1] == 0xB5 if t else word(e) & 0xFFFF4000 == 0xE92D4000
        if owner.get(e, e) != e and not prologue:
            del funcs[e]
    return funcs


def main():
    load(sys.argv[1] if len(sys.argv) > 1 and not sys.argv[1].startswith('-') else 'baserom.gba')
    funcs = run()
    code = set()
    for t, insns, pools in funcs.values():
        for a, n in insns.items():
            code.update(range(a, a + n))
    pool = {p for _, _, ps in funcs.values() for p in ps}
    nt = sum(1 for t, _, _ in funcs.values() if t)
    print(f'functions {len(funcs)} (thumb {nt}, arm {len(funcs) - nt})')
    print(f'code bytes {len(code)}, literal pool words {len(pool)}')
    lo, hi = min(funcs), max(funcs)
    print(f'functions from {lo:08X} to {hi:08X}')
    assert ROM in funcs and len(funcs) > 1000, 'the entry and the bulk of the code must be found'
    if '--write' in sys.argv:  # merged: the names already given and the data symbols stay
        names, data = {}, []
        try:
            for line in open('symbols.txt'):
                if line.strip() and not line.startswith('#'):
                    a, name, size, kind = line.split()[:4]
                    if kind in ('thumb', 'arm'):
                        names[int(a, 16)] = name
                    else:
                        data.append(line.rstrip('\n'))
        except FileNotFoundError:
            pass
        lines = []
        entries = sorted(funcs)
        for k, e in enumerate(entries):
            t, insns, pools = funcs[e]
            end = max([a + n for a, n in insns.items()] + [p + 4 for p in pools if p >= e and p < e + 0x1000])
            if k + 1 < len(entries):
                end = min(end, entries[k + 1])  # a branch into a neighbour is not its body
            lines.append(f'{e:08X} {names.get(e, f"sub_{e:08X}")} {end - e:X} {"thumb" if t else "arm"}')
        with open('symbols.txt', 'w', newline='\n') as f:
            f.write('# address name size type: functions (thumb/arm; tools/disasm.py --write keeps their names), data\n')
            f.write('\n'.join(sorted(lines + data)) + '\n')
        print('symbols.txt written')


if __name__ == '__main__':
    main()
