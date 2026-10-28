/* NONMATCHING: fill slots are a u16 z[6] array with pointer locals p1..p5 = &z[k] set before the first loop (frame,
 * z, volatile found at sp+0xc and p4/p5 spills all as in the ROM). Round 9 (130 -> 120): count read into c before the
 * pointer set-up, pw = &gUnk_08078210 kept in r4 across the call, relocation loop as a goto loop. Round 10 (120 -> 62):
 * the dead `ldrb x09; subs #1` is an unused abs-difference block (row 86); the second loop is a block-scoped u32 j in
 * `if (j < n) do {...} while (++j < n);` (gives the separate i / i+1 registers and r6 copy); the 0x108 as a
 * function-scope `off` set at the top gives i=r3, pw=r4 as in the ROM. Left: ROM rematerialises 0x108 in the loop
 * (r5, a reload reg: the pseudo is unallocated), ours keeps `off` in r5 for its whole life, so reload temps differ
 * (r5 vs r0/r6). Real loops (for/do-while) strength-reduce the first loop; off used in loop 2: worse.
 * Round 11: `off = 0x108` moved before the loop / after c / in the loop body: 64-94; do-while hill-climb (levels 1-3) nothing.
 * Round 12: no `off` (`t = w->ent[i] + 0x108` or `ent[i] += (u32)w->ent`): loop exact but the constant is a local
 * pseudo in r3, pushing i to r4 / pw to r5 (94-96). Explicit `u32 *a = (u32 *)((u8 *)w + off) + i` with off set just before
 * `if (found < c)`: off global in r5, hoisted out of the loop (76). r5 is the ROM's reload register everywhere (#6, found,
 * the r8 literal): off must be in r5 and then evicted by reload, which ours never does (it picks free r0/r2/r6).
 * Round 13: -dg shows off (REG_EQUIV 264) in r5 used once; the loop's other 264 is a reload (insn `w + 264`) and reload
 * picks free r6 for it; the ROM probably spilled r5 instead (evicting off; inheritance then reuses r5 for both 264s),
 * which needs r6 busy across loop 1. asm uses of p1-p5 / c / off / pw after loop 1: no better (62-100).
 * Round 14: drop off; in the loop `q = i * 4; k = 0x108; asm volatile("" : "+r"(k)); a = (u32 *)((u8 *)w + k + q);
 * t = *a + k; *a = (u32)w + t;` plus `asm("" :: "r"(k))` after `gUnk_03000928 = 0` (k global, low priority: r5) gives
 * the ROM loop with i r3 / pw r4 exactly (70 raw), but the rest loses the ROM's r5 reload register (the ROM spilled off
 * from r5 and reload then reuses r5 everywhere). Not kept (62 here).
 */
#include "global.h"

struct Ent {
    u8 pad_00[4];
    u8 type;
    u8 pad_05[3];
    u8 x08;
    u8 x09;
};

struct W1 {
    u8 pad_00[4];
    u32 count;
    u8 pad_08[0x100];
    u32 ent[1];
};

struct P {
    u8 pad_00[0x70];
    s32 x70;
};

extern struct W1 *gUnk_08078210;
extern u8 *gUnk_0807820C;
extern s32 gUnk_030008C8[];
extern s16 gUnk_03001720;
extern s16 gUnk_0300170C;
extern u32 gUnk_0300092C;
extern u32 gUnk_03000928;
extern u8 gUnk_03000900[];
extern u32 gUnk_030008EC;
extern u32 gUnk_030008D0;
extern u32 gUnk_03000000;
extern u8 gUnk_080B51BC;
extern u8 gUnk_03000940[];
extern void *gUnk_03000924;
extern u8 gUnk_030008E8;

void CpuSet(const void *src, void *dst, u32 control);
void sub_08034790(void *src, void *dst, u32 c);
void sub_0802BB20(struct Ent *e, s32 d);
void sub_0802D0BC(struct Ent *e, s32 d);
void sub_08031070(struct Ent *e, s32 d);
void sub_080310D4(struct Ent *e, s32 d);
void sub_08071408(struct Ent *e, s32 d);

void sub_080041B8(struct P *p)
{
    u16 z[6];
    u16 *p1, *p2, *p3, *p4, *p5;
    volatile u32 found = 0;
    u32 i;
    struct Ent *e;
    struct W1 *w;
    u32 k;
    u32 c;
    u32 off;
    struct W1 **pw;

    off = 0x108;
    {
        u8 *src = (u8 *)p + p->x70;
        pw = &gUnk_08078210;
        sub_08034790(src, *pw, 0);
    }
    i = 0;
    c = (*pw)->count;
    p1 = &z[1];
    p2 = &z[2];
    p3 = &z[3];
    p4 = &z[4];
    p5 = &z[5];
    if (found < c) {
    loop:
        w = *pw;
        {
            u32 t = w->ent[i] + off;
            w->ent[i] = (u32)w + t;
        }
        i++;
        if (i < w->count)
            goto loop;
    }
    gUnk_030008C8[0] = gUnk_03001720 / 16;
    gUnk_030008C8[1] = gUnk_0300170C / 16;
    gUnk_0300092C = 0;
    gUnk_03000928 = 0;
    z[0] = 0;
    CpuSet(z, gUnk_03000900, 0x01000012);
    gUnk_030008EC = -1;
    gUnk_030008D0 = 0;
    *p1 = 0;
    CpuSet(p1, gUnk_0807820C + 0x600C, 0x01001000);
    *p2 = 0;
    CpuSet(p2, gUnk_0807820C + 0x800C, 0x01001000);
    *p3 = 0;
    CpuSet(p3, gUnk_0807820C + 0xA00C, 0x01001000);
    gUnk_03000000 = gUnk_080B51BC;
    *p4 = 0;
    CpuSet(p4, gUnk_03000940, 0x01000012);
    *p5 = 0;
    CpuSet(p5, gUnk_03000924, 0x01000002);
    {
    u32 j;
    j = 0;
    if (j < gUnk_08078210->count) do {
        e = (struct Ent *)gUnk_08078210->ent[j];
        if (e->x08 != 0) {
            { s32 d = e->x09 - 1; if (d < 0) d = -d; }
            if (e->type == 0x23)
                sub_0802BB20(e, gUnk_08078210->ent[j + 1] - (u32)e);
            if (e->type == 0x2B)
                sub_0802D0BC(e, gUnk_08078210->ent[j + 1] - (u32)e);
            if (e->type == 0x25)
                sub_08031070(e, gUnk_08078210->ent[j + 1] - (u32)e);
        }
        if ((u8)(e->type - 0x42) < 2 || e->type == 0x4C)
            sub_080310D4(e, gUnk_08078210->ent[j + 1] - (u32)e);
        if ((u8)(e->type - 0x3D) < 5 && found == 0) {
            sub_08071408(e, gUnk_08078210->ent[j + 1] - (u32)e);
            found = 1;
        }
    } while (++j < gUnk_08078210->count);
    }
    *(s32 *)(gUnk_0807820C + 0xC00C) = (((gUnk_03001720 + 0xFF) >> 8) << 5) * (((gUnk_0300170C + 0xFF) >> 8) << 5);
    gUnk_030008E8 = (gUnk_03001720 + 0xFF) >> 8;
    if (gUnk_030008E8 != 0)
        gUnk_030008E8 = gUnk_030008E8 - 1;
}
