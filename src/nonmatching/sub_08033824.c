/* NONMATCHING (diff 34 lines, was 68): px/py at function scope (u16 *px = &gUnk_030012A0 for the x load and the first
 * chain puts the arm pointer in r4 and x in r6 as in the ROM; the `movs r5, #0; ldrsh r6, [r4, r5]` entry matches).
 * py is used only for the y load and the final compare: in the ROM it gets no register (rematerialised `ldr r5, =`),
 * and the second chain loads &gUnk_03001710 into r3 itself. Reading of the ROM: global alloc gives px r4, x r6, two of
 * keep/ud r5/r7 (then reload evicts r5 and r7 as spill regs: keep at sp, ud at sp+4), ub r8, k sb, y sl. Here k still
 * takes r5 and ud sb (not evicted; frame 4 instead of 8). Empty asm on k/ud and do-while(0) on y/k are greedy-found.
 * Round 10 tried: px block-scoped (old draft), py block for the second chain, do-while 0-3 levels on y x k ud keep.
 * Round 12: greedy over do-while(0)/empty-asm insertion (86 -> 52); do-while on ud (1-3 levels) gives ud r5 but then
 * py takes r8 and nothing is evicted (76); py used everywhere (66, py kept in r5).
 * Round 13: pseudos 26 px/27 py/28 keep/29 x/30 y/31 k/33 ud/35 ub. ROM = global px r4, x r6, ub r8, k sb, y sl, r5/r7 to two of py/ud/keep, then reload needs 2 spill regs (k in sb must be copied to r5 for `subs`, w=0x140 is an unallocated equiv reloaded into r7) and evicts both. Draft minus asm(k)/do-whiles plus `asm("" :: "r"(py))` after the y load and `do { asm("" :: "r"(ud)); } while (0)` at the end gives exactly px r4 ud r5 x r6 py r7 ub r8 k sb y sl, but ua then takes ip (r0 busy), only one spill reg is needed, nothing is evicted: 106. Greedy do-while(0) (0-4 levels on every set) from the plain draft always returns to this 52 (k r5).
 * Round 14: Round 13's exact-global-alloc config (asm(py) after the y load, do { asm(ud) } while (0) at the end, no
 * k asm/do-whiles) now gives 58: ud keeps r5, still only one spill reg needed. Not pursued further.
 * Round 15: keep/ud as `volatile u32` locals (keep at sp, ud at sp+4 and frame 8 as the ROM) frees r5/r7, so py/y/k
 * shift down (98-128). Round 13 config (58) analysed: ud keeps r5 because the k copy for `subs` reloads into r7 (free)
 * instead of r5; in the ROM that reload takes r5 and evicts ud.
 * Round 16: not worked (time).
 * Round 17 (52 -> 34, register-normalised 14 -> 10): plain y/k sets, `do { keep = 1; } while (0)` (keep now beats py:
 * global = px r4 ud r5 x r6 keep r7 ub r8 k sb y sl, py unallocated as in the ROM; keep evicted by the chain-1 0x140
 * reload into r7 -> sp), lo assigned in the first chain-2 test and `asm("" :: "r"(lo))` at the top of the `ub < lo`
 * arm (lo refs 4 -> it takes r2 before &gUnk_03001710, which then gets r3 as in the ROM; hi r4). Left: ud is not
 * evicted (frame 4, the k reloads use r7 not r5). Reload picks spill regs per insn by "uses" (sum of REG_N_REFS of
 * pseudos live there, zero-use call-used regs first): ud (weighted refs 7) > keep (5) so r7 always wins over r5;
 * keep 2-level do-while (refs 6+) instead evicts locals (78), ud plain asm (refs 3) loses r5 in global (56-70).
 * scratch/gccdbg in agent5 had a reload1.c patched to print those per-insn uses (RDBG=1).
 * Round 18 (unchanged, 34): RDBG measured: uses(reg r) = REG_N_REFS * (12 - r) for r0-r7 (count_pseudo counts each
 * live pseudo once per hard reg above it). At the w insn (121) and the lo insn (207) the candidates are r7 keep 4*5=20,
 * r6 x 4*6=24, r4 hi 3*8=24, r0 ua 2*12=24, r5 ud 4*7=28: the cheapest (r7) wins at both insns in the same pass, so
 * ud is never evicted; the ROM needs r7 at 121 and r5 at 207 with keep and ud live at both, impossible with constant
 * refs. Tried: keep 3-level do-while (refs 6: evicts ua/x instead, 78-90), ud refs 2/3, asm(ua) after its set (34, no
 * change), lo computed before hi (84), volatile keep and/or ud with or without py replaced by direct reads (74-96).
 * Final-pass reload regs are round-robin over the free spill regs, so with ud in memory the k copy (196) would get r5
 * and the ud reload (260) r7 as in the ROM: the only missing piece is ud's eviction (or a global-MEM ud).
 * Round 19 (unchanged, 34): memory-ud tried: asm("" :: "m"(ud)) forces a stack home (code-free) but a u16 ud is then
 * strh/ldrsh (80-88), a u32 ud = (u16)(d * 2) is read with ldrsh from sp (72-98, ub spilled instead); u32 m[2] /
 * udm[1] arrays are scalarised into registers (keep r4, ud r5: 112). The ROM's `ldr r7, [sp, #4]; lsls; asrs` is
 * only a spilled SImode pseudo, so ud must be evicted by reload, not a memory local.
 */
#include "global.h"

extern u16 gUnk_030012A0;
extern u16 gUnk_03001710;
extern u32 gUnk_03001A1C;

void sub_08033440(void);

void sub_08033824(s32 a, s32 b, s32 c, s32 d)
{
    u16 *px = &gUnk_030012A0;
    u16 *py = &gUnk_03001710;
    u32 keep;
    s32 x;
    s32 y;
    s32 k;
    s32 w;
    u16 ud;
    u16 ua;
    u16 ub;
    s16 sc;
    s32 lo, hi;

    do { keep = 1; } while (0);
    x = (s16)*px;
    y = (s16)*py;
    k = 0x80;
    w = 0x140;
    ud = d * 2;
    ua = a * 2;
    ub = b * 2;
    sc = c * 2;

    {

    if (sc < x + 0x60) {
        (*px)--;
        sub_08033440();
    } else if (sc > x + 0x140) {
        (*px)++;
        sub_08033440();
    } else if ((s16)ua < x + 0x60) {
        (*px)--;
        sub_08033440();
    } else if ((s16)ua > x + 0x140) {
        (*px)++;
        sub_08033440();
    }

    }
    hi = (s16)gUnk_03001710 + w - k - 0x3C;
    if ((s16)ud < (lo = (s16)gUnk_03001710 + k)) {
        gUnk_03001710 -= 2;
        sub_08033440();
    } else if ((s16)ud > hi) {
        gUnk_03001710 += 2;
        sub_08033440();
    } else if ((s16)ub < lo) {
        asm("" :: "r"(lo));
        gUnk_03001710 += 2;
        sub_08033440();
    } else if ((s16)ub > hi) {
        gUnk_03001710 += 2;
        sub_08033440();
        keep = 0;
    }
    do { asm("" :: "r"(ud)); } while (0);

    if (keep == 0 || (x == (s16)gUnk_030012A0 && y == (s16)*py))
        gUnk_03001A1C |= 0x80000;
}
