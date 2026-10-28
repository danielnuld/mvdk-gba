/* NONMATCHING: 208 -> 184 (round 10: e->x4/x5/x6 read into block-scoped a0..a2 then `x = a0 << 3` etc., giving the
 * ROM's ldrb-into-temps then lsls-into-new-registers shape). The copy loop steps i by a variable n = 0x400 (the ROM keeps
 * the step in ip and steps the givs by ip << 1), which makes loop.c strength-reduce. Left: the ROM reduces
 * &g->x120[i] and the x11C destination but not &g->x920[i] (recomputed from i each pass; &g->x120[i + 0x400] and a
 * byte-offset form behave the same), copies g into r7 and loads d1 = x118 after i = 0; ours reduces all three, so
 * the registers around the loop differ. In the tail x/x2/one are r5/r6/r4 (ROM r6/r4/r5), and the ROM hoists the
 * constant 1 of the anim[2] loop call into r8 (ours keeps movs #1 in the loop); do-while(0) on the x, x2 statements and
 * the anim[1] call did not move them. v as a u16[1] array fixes the stack slots (v at sp+8 before fill).
 * Round 12 (184 -> 144): the copy loop counts with its own j and ends its body with an empty asm("" :: "r"(j)):
 * x920[j] is then recomputed from j each pass as in the ROM (only x120 and x11C reduced, steps ip << 1). Left: d1 /
 * x11C giv registers swapped (r6/r4 vs ROM r4/r6) and the x11C step hoisted into sl; the anim loop does not copy the
 * gUnk_030000FC address into r7 (ROM `adds r7, r6, #0`; &(*pg)->anim[i], anim + i, a block g, <= 13, do-while: same);
 * the tail registers. A label after `d1 = g->x118`, i = 0 before it, d1 in the for header or between the DMAs: no
 * better (raw greedy counts below 144 came from extra loads or uninitialised asm reads).
 * Round 13 (144 -> 64): tail fixed: x2 split into a block temp `t2 = a2 << 3` (local-alloc puts it in r4, the 1 in r5,
 * so x gets r6), `asm("" :: "r"(aN))` after each `x/y/t2 = aN << 3`, and the anim[2] loop as
 * `if (x < x2) { struct G **pg = &gUnk_030000FC; do ... while (x < x2); }` (fewer loop insns: loop.c now hoists
 * the constant 1 into r8 and pg into sb). Anim loop: `struct G **pg = &gUnk_030000FC; asm("" : "+r"(pg));` gives the
 * ROM copy (adds rN, r6) but pg gets r4 (ROM r7: in the ROM r4 is busy from the anim loop to the DMAs, so every
 * register after it is shifted by one). Left: that r4, the DMA-loop giv registers, `movs r0, #0` / `adds r5, r2` order
 * at entry.
 * Round 14 (64 -> 46): ROM r4 is busy from before the anim loop to the DMA block (an invisible pseudo): a code-free
 * dummy `u32 dm; do{x4} asm("" : "=l"(dm)); ... do{x4} asm("" :: "l"(dm));` (=l: low reg, 4 do-while levels for
 * priority) before the loop / before the xC8 test takes r4; 4 empty asm("") fillers after pg's asm lower pg's priority
 * (live_length) so it gets r7: anim loop and post-loop registers now match. asm("" :: "r"(e)) before `if (e->id >= 0)`
 * puts e in r8 (const in sb); do-while(0) on g->x112E = 0. Left: entry `movs r0,#0`/`adds r5` order, and the DMA
 * preheader: ROM sets j/DMA base before the g copy and loads x118/x11C late (d1 r4, x11C r6; ours r6/r4, the x11C
 * address derived from 0x118 + 4). d1 = g->x118 moved into the for init / before x112E = 0, g re-read: worse.
 * Round 15: the ROM's DMA-preheader order (j = 0, DMA base, g copy, &x118, ip, sb, then the x118/x11C loads) is
 * loop.c's: the loads are hoisted movables, i.e. g->x118 / g->x11C are read inside the loop. `&((u16 *)g->x118)[j]`
 * and `[j]` for x11C in the body (e1): loads land after the hoisted constants as in the ROM, but both givs step by
 * ip << 1 hoisted (ROM: x118 by a constant 0x800 in the loop, x11C by ip << 1 in the loop): 86. With an extra
 * `k += 0x400` biv the x118[j] giv gets the 0x800 constant step (but k stays: 108-132); `n = 0x400;
 * asm("+r"(n))` inside the loop / j += 0x400 / j += (n = 0x400): 72-160. Not kept (46 still best).
 * Round 16: `x118[j]` plus an extra biv k (k += 0x400 in the for header) used only for `&((u16 *)g->x11C)[k]`:
 * the x118 giv then steps by the constant 0x800 inside the loop and its load lands after the hoisted constants, as in
 * the ROM, but x11C[k] stays unreduced (sl + k << 1) and k is kept (130); k += n: 84; a byte-offset k for x118
 * (g->x118 + k, k += 0x800): k not reduced (132). Not kept.
 * Round 18 (46 -> 34 raw, 6 register-normalised): the DMA loop now has the ROM preheader and body. Mechanism (loop.c
 * runs twice, cse2 after both): the x118 destination indexes a second biv k (k += n; n is a local assigned inside the
 * body between the dst store and the ctrl store, so its hoisted copy lands after &x118 and before the ctrl constant
 * as in the ROM); k's only use is that giv, so pass 1 reduces it and eliminates k, and pass 2 hoists its step
 * (n << 1) into the preheader, where cse2 folds it to 0x800 and update_equiv_regs moves it back next to its single
 * use (the ROM's in-loop `movs #0x80; lsls #4; adds`). x120[j] and x11C[j] must both be reduced in pass 2 (their
 * n << 1 steps stay in the loop and cse2 merges them into one lsls): x11C's address chain is "not safe" in pass 1
 * because g is re-read from gUnk_030000FC in the body (PRE turns that into the ROM's late `adds r7, r3` copy), and
 * x120's base (g + 0x120, life 1) is moved only in pass 2 and only while the loop is <= 26 insns (threshold = 2 *
 * (1 + 12 non-fixed regs); every move lowers it by 3, so x920's base is never moved): the old asm("" :: "r"(j)) had
 * to go (it was the 27th insn). Left: the loop registers (ROM x118 r4, j r5, x11C r6, g r7; ours r5/r7/r4/r6). By
 * priority j (refs 9, live 76: live_length counts notes too) can never precede x11C (2*7/22 = .64), so the ROM order
 * must come from global.c's find_reg tie-break (register least used by local pseudos), not from lowest-free; not
 * pursued. Permuter "better" outputs (17530) cache gUnk->anim across calls: behaviour change, discarded.
 * Round 19 (unchanged, 34): global.c find_reg: pass 0 takes the lowest register already in regs_used_so_far that no
 * conflicting allocno prefers, pass 1 the lowest free; copy/hard-reg preferences would override, but the dump shows
 * none for the DMA-loop pseudos, so the ROM order (x118 r4, j r5, x11C r6, g r7) would need the priority order
 * x118 > j > x11C > g (ours: x11C .636, x118 .5, g .364, j .355 -> r4, r5, r6, r7), i.e. j's live length below ~33
 * (it is 76: set at the preheader top, ~24 deleted-note slots before the giv loads). Reusing the dm pseudo as the
 * x118 destination (`dma[1] = (u32)(dm = ...)`): 124. Not pursued further.
 */
#include "global.h"

struct AnimFrame {
    u8 x0;
    u8 x1;
    u8 pad2[6];
    void *x8;
    u8 padC[0x18];
};

struct AnimDef {
    u16 x0;
    u16 x2;
    u16 x4;
    u16 x6;
    u8 x8;
    u8 pad9[3];
    struct AnimFrame *frames;
    u32 *x10;
    u32 *x14;
};

struct AnimState {
    struct AnimDef *def;
    u16 x4;
    u16 x6;
    u16 x8;
    u16 xA;
    u8 xC;
    u8 xD;
    u16 xE;
    u8 x10;
    u8 pad11[3];
};

struct Ent {
    s32 id;
    u8 x4;
    u8 x5;
    u8 x6;
    u8 pad7[0xD];
};

struct Menu {
    u8 x0;
    u8 x1;
    u8 pad2[2];
    struct Ent ents[3];
    struct Ent items[6];
    s32 xB8;
    u8 padBC[4];
    u32 xC0;
    void (*xC4)(void);
    void (*xC8)(u16 *);
};

struct G {
    struct AnimState anim[14];
    u8 *x118;
    u8 *x11C;
    u16 x120[0x400];
    u16 x920[0x400];
    u8 pad1120[4];
    s32 x1124;
    struct Menu *x1128;
    s16 x112C;
    s16 x112E;
};

extern struct G *gUnk_030000FC;
extern u8 gUnk_03000EA0[];

u32 sub_08029C20(void);
void sub_0801B2CC(void *p);
void sub_08028128(struct AnimState *a);
void sub_0802834C(struct Menu *m, s32 sel);
void sub_080281C8(void *a, u32 x, u32 y, u16 *idx, s32 flag);
void sub_0801B4BC(void);

#define DMA3_SET(src, dst, ctrl)                                \
    {                                                           \
        volatile u32 *dma = (volatile u32 *)0x040000D4;         \
        dma[0] = (u32)(src);                                    \
        dma[1] = (u32)(dst);                                    \
        dma[2] = (ctrl);                                        \
        dma[2];                                                 \
    }

void sub_08028E44(void)
{
    u32 fill; u32 dm;
    u16 v[1];
    struct Ent *e;
    struct AnimState *a;
    s32 i;
    u32 x, y, x2, step;

    v[0] = 0;
    e = &gUnk_030000FC->x1128->ents[gUnk_030000FC->x1124];
    a = gUnk_030000FC->anim;
    if (e->id == -1)
        a = &gUnk_030000FC->anim[4];
    if (sub_08029C20() == 0)
        sub_0801B2CC(a->def->frames[*(s16 *)&a->xA].x8);
    fill = 0xA0;
    DMA3_SET(&fill, gUnk_03000EA0, 0x85000100);
    do { do { do { do { asm("" : "=l"(dm)); } while (0); } while (0); } while (0); } while (0);
    { struct G **pg = &gUnk_030000FC; asm("" : "+r"(pg)); asm(""); asm(""); asm(""); asm(""); for (i = 0; i < 14; i++)
        sub_08028128(&(*pg)->anim[i]); }
    if (gUnk_030000FC->x112E != 0)
        sub_0802834C(gUnk_030000FC->x1128, gUnk_030000FC->x1124);
    do { do { do { do { asm("" :: "l"(dm)); } while (0); } while (0); } while (0); } while (0);
    if (gUnk_030000FC->x1128->xC8 != 0)
        gUnk_030000FC->x1128->xC8(v);
    if (gUnk_030000FC->x112E != 0) {
        struct G *g = gUnk_030000FC;
        do { g->x112E = 0; } while (0);
        { s32 j, k, n; for (j = 0, k = 0; j < 0x400; j += n) {
            volatile u32 *dma = (volatile u32 *)0x040000D4;
            dma[0] = (u32)&gUnk_030000FC->x120[j];
            dma[1] = (u32)&((u16 *)gUnk_030000FC->x118)[k];
            n = 0x400;
            dma[2] = 0x80000400;
            dma[2];
            DMA3_SET(&gUnk_030000FC->x920[j], &((u16 *)gUnk_030000FC->x11C)[j], 0x80000400);
            k += n;
        } }
    }
    asm("" :: "r"(e));
    if (e->id >= 0) {
        u32 t2;
        { u32 a0 = e->x4, a1 = e->x5, a2 = e->x6;
        x = a0 << 3; asm("" :: "r"(a0));
        y = a1 << 3; asm("" :: "r"(a1));
        t2 = a2 << 3; asm("" :: "r"(a2)); }
        sub_080281C8(gUnk_030000FC->anim, x, y, v, 1);
        t2 -= gUnk_030000FC->anim[1].def->x8;
        sub_080281C8(&gUnk_030000FC->anim[1], x2 = x + t2, y, v, 1);
        step = gUnk_030000FC->anim[2].def->x8;
        x += gUnk_030000FC->anim[0].def->x8;
        if ((s32)x < (s32)x2) { struct G **pg = &gUnk_030000FC; do {
            sub_080281C8(&(*pg)->anim[2], x, y, v, 1); x += step; } while ((s32)x < (s32)x2); }
    } else {
        sub_080281C8(&gUnk_030000FC->anim[4], e->x4, e->x5, v, 1);
    }
    sub_0801B4BC();
    DMA3_SET(gUnk_03000EA0, 0x07000000, 0x84000100);
}
