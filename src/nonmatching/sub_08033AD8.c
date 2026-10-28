/* NONMATCHING (diff 128 lines, was 146): 0x140 is a local w (the ROM rematerialises it, so x spills to [sp,#8] as in the
 * ROM) and yhi is built in three statements (yy + w, - k, - 0x3C, not folded). Round 10: w declared before k stops CSE
 * deriving w as k + 0xC0 and gives the ROM's `mov sb, r3` d copy; a block-scoped u16 *px for the first chain's +-1
 * arms; yy loaded inside a 2-level do-while. Left: w still gets r4 (ROM: no register, rematerialised), so the
 * gUnk_030012A0 pointer lands in r5 (ROM r4) and yhi in r4 (ROM t1 = yy + w - k in r1, yhi = t1 - 0x3C in r2).
 * Tried: w literal at 1-3 of its uses, w set later, yhi as one expression / via a temp (worse), the scroll inline as
 * d + g, do-while 1-4 levels on yhi/ylo/t (worse).
 * Round 12: greg dump: keep/x/y spilled, r r6, k r8, ud sb, ub sl, ua ip already as the ROM; w (lowest priority) gets r4
 * because ptrX (pseudo for &gUnk_030012A0) conflicts with hard r4 in block 0 and takes r5. ROM: ptrX r4, w r7 then
 * kicked out by reload (r7 is the reload reg, w rematerialised). Greedy empty asm uses (w, x, y, k, r) and an
 * address-taken label at all 31 statement boundaries: 126 at best.
 * Round 13 (not worked to the end, unchanged): the hard-r4 conflict of ptrX/x/y in block 0 is not from the ldrsh
 * scratches (they stay (scratch) until reload) nor from a visible hard-reg set in the .lreg block 0; still unexplained.
 * Round 14: not worked (time spent on sub_08072368).
 * Round 15: the hard-r4 conflict of ptrX is pseudo 38 (the &gUnk_03001710 pool load for the y read, REG_EQUIV,
 * block-0 local): local-alloc gives it r4 since r0-r3 hold a-d (d is local r3 until reload evicts it to sb). In the ROM
 * it got no register (reloaded into r5 by `ldr r5, =`). Address-taken label before the y load: params go global (196);
 * asm +r on a py copy, asm on d at entry: no change / 156.
 * Round 16: ROM reading: r4 holds &gUnk_030012A0 in the x part and is reloaded with &gUnk_03001710 for the y part,
 * so pseudo 38 was most likely local-allocated to r5 and evicted by reload (r5 spill reg, `ldr r5, =` rematerialised),
 * not unallocated. Function-scope `u16 *py` + asm("" :: "g"(py)) at the end: 180; asm "g"(w) at the end: 164. Unchanged.
 * Round 17: not worked (time spent on sub_080386DC / sub_08004634).
 * Round 18 (unchanged, 128 raw / 12 register-normalised): `s32 w = 0x140` declared before the x/y loads makes w
 * conflict with every block-0 local, so it gets no register and is rematerialised per use as in the ROM (`movs
 * r7, #0xa0; lsls` / `movs r3, ...`), but then x stays in r7 (the ROM spills it: its r7 is the y load temp), d is
 * no longer copied to sb and the frame shrinks to 8: 168 raw / 24. A block-0 dummy `=l` occupant (asm at the
 * top, use before the x part) lands in r4 but shifts x into r8: 164-176. The ROM's block-0 locals (x temp r5,
 * zero r6, &03001710 r5, zero r3, y temp r7) all avoid r4, which only ptrX occupies: still unexplained.
 * Round 19 (unchanged, 128 / 12): a function-scope `u16 *py = &gUnk_03001710` for the y load and the final
 * compare makes pseudo 38 global and register-less (no block-0 r4 conflict): ptrX gets r4 as in the ROM, but x
 * then takes r7 and is not spilled, ud goes to r5 and is evicted to the stack, w to sl: 184 / 32. The block-0
 * r4 problem and the w register are coupled: fixing r4 alone frees a low register that w or ud then take.
 */
#include "global.h"

extern u16 gUnk_030012A0;
extern u16 gUnk_03001710;
extern u32 gUnk_03001A1C;

void sub_08033440(void);

static inline void scrollX(s16 d)
{
    gUnk_030012A0 += d;
    sub_08033440();
}

static inline void scrollY(s16 d)
{
    gUnk_03001710 += d;
    sub_08033440();
}

u32 sub_08033AD8(s32 a, s32 b, s32 c, s32 d)
{
    u32 keep = 1;
    s32 x = *(s16 *)&gUnk_030012A0;
    s32 y = *(s16 *)&gUnk_03001710;
    u32 r = 1;
    s32 w = 0x140;
    s32 k = 0x80;
    s32 ud = ((u32)d << 17) >> 16;
    s32 ua = ((u32)a << 17) >> 16;
    s32 ub = ((u32)b << 17) >> 16;
    s32 sc = (c << 17) >> 16;
    s32 v;

    {
    u16 *px = &gUnk_030012A0;
    if (sc < x + 0x60) {
        (*px)--;
        sub_08033440();
        r = 0;
    } else if (sc > x + w) {
        (*px)++;
        sub_08033440();
        r = 0;
    } else {
        v = (s16)ua;
        if (v < x + 0x60) {
            scrollX(v - (gUnk_030012A0 + 0xA0));
            r = 0;
        } else if (v > x + w) {
            scrollX(v - (gUnk_030012A0 + w));
            r = 0;
        }
    }
    }
    {
        s32 yy;
        s32 yhi, ylo, t;
        do { do { yy = *(s16 *)&gUnk_03001710; } while (0); } while (0);
        yhi = yy + w;
        yhi -= k;
        yhi -= 0x3C;
        t = (s16)ud;
        ylo = yy + k;
        if (t < ylo) {
            gUnk_03001710 -= 4;
            sub_08033440();
            r = 0;
        } else if (t > yhi) {
            gUnk_03001710 += 4;
            sub_08033440();
            r = 0;
        } else {
            v = (s16)ub;
            if (v < ylo) {
                scrollY(v - (gUnk_03001710 + k));
                r = 0;
            } else if (v > yhi) {
                scrollY(v - yhi);
                keep = 0;
                r = 0;
            }
        }
    }
    if (keep == 0 || (x == *(s16 *)&gUnk_030012A0 && y == *(s16 *)&gUnk_03001710))
        gUnk_03001A1C |= 0x80000;
    return r;
}
