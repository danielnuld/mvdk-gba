/* NONMATCHING: index loops (a[pos], pos += step in the for header, i++ first) and locals declared in spill-slot order
   (pos, step, dx, dy, fill, alt, a) fix the loop and stack layout; the .b field is an array at offset 2 (x02[k*2]) to get
   base+2 added separately. Left: the colour index c should live in r8 (shared with col) and be scaled before pal
   (ROM: col*2 then pal*32), and the first b[] store's address goes to r3/r2 instead of r0.
   Round 10 (no gain): c folded into col (`col = gUnk_0807DC88[k]; col = ...x10[col]`) gives the ROM's r8 sharing but
   rotates every reload register (208); store forms b[f()] =, idx local, dst = b + f(), value local, do-while(0) on dst
   or value, a `struct Pal *q` local (all 152 or worse); permuter outputs only changed behaviour.
 * Round 12: 152 -> 22 by making the call result a function-scope `u32 idx` (global pseudo) in the two first b[] stores:
 * local-alloc no longer ties the shift to the call's r0 copy, so the address goes to r3/r2 as in the ROM. Left: c in r8
 * (folding c into col gives r8 but rotates reload registers: 308; plus `x10[col]` with plain e->pal (no D()) gives the
 * ROM's col*2-before-pal order, 4 normalised lines, but CSE then shares pal>>28 with alt's lookup: 116 raw), and the
 * last loop's b[idx] address in r2 vs r1. Tried: D()/casts/inline on alt's pal, a label before alt (136), pointer forms
 * of the x10/x16 lookup (48+), greedy asm/do-while insertion (no gain).
 * Round 13: c can only get r8 by sharing col's pseudo (it conflicts with no low register); fold forms tried: col =
 * table[k] with x10[col] / x10[(u8)col] / plain e->pal (184-308: the reload regs from the very first block on rotate,
 * e.g. `mov r3, sb` once instead of the ROM's r0 then r1 reloads), `u8 c; col = c;` (308), `x10[col = c]` (22, same as
 * now), an asm use of c after the mode-2 call (c to sl, b spilled: 168). Register dispositions of the fold and of this
 * draft are identical for pseudos 22-95 and the "Spilling for insn" lists match: the rotation comes from reload.
 * Round 14: only re-checked the col fold (`col = gUnk_0807DC88[e->k]; x10[col]`): the mode-0 loop layout changes
 * too (more than reload rotation), not pursued.
 * Round 15: 22 -> 8. The col fold (`col = gUnk_0807DC88[e->k]; col = ...x10[col]` with plain e->pal: the ROM's col*2
 * before pal*32) plus the alt index through an asm-tied copy of the cell word (`v = *(u32 *)e; asm("" : "=r"(w) :
 * "0"(v)); ...[w >> 28]`: a new value of the word pseudo, so CSE recomputes lsrs r5,#28 as the ROM does; feeding the
 * mem straight to the asm reloads it). That alone fixes the reload rotation (r3 no longer a spill reg: the col reload
 * `mov r3, r8` is gone) but the word pseudo (refs 10) outranks k<<4 (0.536 vs 0.323) and takes r3; a triple
 * do-while(0) around `col = gUnk_0807DC88[e->k]` (loop-depth-weighted refs of k<<4: 0.87) restores the order (1, 2 or
 * 4 levels: 124-134). Left: last loop `if (b[idx] != col) b[idx] = alt;` address pseudo (global: set in one block,
 * used in the next) in r1, ROM r2 (b reload r1). Tried: a q pointer, local or function-scope shared with the other
 * b[] stores (8-44), address forms, asm uses of cur (cur moves to r2: 154), dummy "=l" reservations before/inside the
 * if (dm takes r0/r2 and reload then needs r3: 140-216), greedy asm("")/asm uses of idx/cur (no gain). */
#include "global.h"

struct Map {
    s32 head;
    u8 pad[0x4008];
    u16 l0[0x1000];
    u16 l1[0x1000];
    u16 l2[0x1000];
};

struct Pal {
    u16 x00[1];
    u16 x02[7];
    u16 x10[3];
    u16 x16[3];
    s32 x1C;
};

struct Cell {
    u32 pad:24;
    u32 k:4;
    u32 pal:4;
};

extern struct Map *gUnk_0807820C;
extern s16 gUnk_0807DC70[][3];
extern u8 gUnk_0807DC88[];
extern u16 gUnk_03000E60;
extern struct Pal gUnk_03000210[];

u32 sub_080064B0(s32 x, s32 y);

static inline u32 D(u8 k)
{
    return k;
}

void sub_080311FC(struct Cell *e, s32 mode)
{
    s32 pos;
    s32 step;
    s32 dx;
    s32 dy;
    u32 fill;
    u32 alt;
    u16 *a;
    u32 x;
    u16 *b;
    u32 y;
    u32 col;
    s32 i;
    u32 idx;
    u16 *p;

    a = gUnk_0807820C->l0;
    b = gUnk_0807820C->l2;
    x = ((u8 *)e)[0];
    y = ((u8 *)e)[1];
    pos = y * 64 + x;
    step = gUnk_0807DC70[D(e->k)][0];
    dx = gUnk_0807DC70[D(e->k)][1];
    dy = gUnk_0807DC70[D(e->k)][2];

    if (mode == 0) {
        col = gUnk_03000E60;
        fill = 0;
        idx = sub_080064B0(x, y);
        b[idx] = gUnk_03000210[e->pal].x02[e->k * 2];
        pos += step;
        x += dx;
        y += dy;
        for (i = 0; i < ((u8 *)e)[2]; i++, x += dx, y += dy, pos += step) {
            u32 idx = sub_080064B0(x, y);
            a[pos] = fill;
            b[idx] = col;
        }
    } else {
        do { do { do { col = gUnk_0807DC88[e->k]; } while (0); } while (0); } while (0);
        if (mode == 2) {
            col = gUnk_03000210[e->pal].x10[col];
            { u32 w; u32 v = *(u32 *)e; asm("" : "=r"(w) : "0"(v)); alt = gUnk_03000210[w >> 28].x10[2]; }
            fill = 0xF;
            idx = sub_080064B0(x, y);
            b[idx] = gUnk_03000210[e->pal].x00[e->k * 2];
        } else {
            col = gUnk_03000210[e->pal].x16[col];
            { u32 w; u32 v = *(u32 *)e; asm("" : "=r"(w) : "0"(v)); alt = gUnk_03000210[w >> 28].x16[2]; }
            fill = 0;
        }
        pos += step;
        x += dx;
        y += dy;
        for (i = 0; i < ((u8 *)e)[2]; i++, x += dx, y += dy, pos += step) {
            u32 idx = sub_080064B0(x, y);
            u32 cur = a[pos];
            if (cur == 0) {
                a[pos] = fill;
                b[idx] = col;
            } else if (cur == fill) {
                if (b[idx] != col)
                    b[idx] = alt;
            }
        }
    }
}
