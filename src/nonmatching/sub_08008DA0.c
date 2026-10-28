/* NONMATCHING: 122 -> 100 (round 10). Round 9's base-pointer form (b = &gUnk_03000A10 after the entry test, i << 2 +
 * b->x9C) plus the first polynomial in a statement expression `b->x82[i] = ({ u = c - t; ... });` puts the x82
 * address before u as in the ROM (a separate `u = ...;` statement computes u first; a static inline bezier helper too);
 * do-while(0) on k = 0x60 (1), i = 0 (20) and that store (1) fix k/i/0x100 registers.
 * Left: the address sum is base + (i << 1) (ROM (i << 1) + base, spilled to sp); every explicit (i << 1) + (u32)x82 form
 * is worse (138-150); the second polynomial comes out as (t * u) << 1 (ROM (u << 1) * t; `u * 2 * t` folds to
 * (t + 0x100) * u); gUnk_03001A1C is not hoisted into sl, gUnk_03000B6C sits in r8 instead of r7.
 * Round 12: ROM register pressure: gUnk_03001A1C and gUnk_03000B6C are hoisted into sl/r7 (ours does not hoist 1A1C), so u is a temp and the x82 address spills. Tried pointer locals for both (CSE propagates them back), a BEZ(t,a,b,c) macro form (second poly folds to (t+0x100)*u, 144), statement-expression / asm "+r"(u) second poly (120-122), greedy empty-asm insertion (asm r(u) at loop top gives 94 but reads u uninitialised: not kept).
 * Round 13: duplicating `if (i == x34 - 1) gUnk_03001A1C |= 0x4300;` into both i == 5 arms makes loop.c hoist &1A1C (savings 2) as in the ROM, but b is spilled instead and cross-jumping no longer merges the arms (146; register-normalised 100 vs 36 for this draft).
 * Round 14: `u32 *pa = &gUnk_03001A1C; asm("" : "+r"(pa));` at the body top makes loop.c hoist it (ROM sl), but pa or b
 * is then spilled instead of the x82 address (106-112, also with a hoisted B6C pointer and do-while levels). Unchanged.
 * Round 15: second polynomial with its own block-scoped `s32 v` (u was global, r4; now local): 100 -> 90.
 * -dg: i << 1 (pseudo 54) is local and takes r4, so t/e get r5/r7; in the ROM the x82 address must be a global
 * pseudo that fails (spilled) and i << 1 gets r3. `(v << 1) * t` gives the ROM second-poly shape (normalised 24 -> 22)
 * but raw 120 (A9E load scheduled later). d = &x82[i] with asm "+r"/"r", labels around the stores: 144-154; greedy
 * asm("" :: "r") over t,k,b,i,e,o: no gain; do-while on the B6C updates lifts it above 0x100 but e keeps r7 (98).
 * Round 16: only re-analysed (time spent on sub_0803393C / sub_080035C0 / sub_080386DC). In the Round 14 asm "+r"(pa)
 * form the 0x97 constant and the 1A1C/A9E pointers are REG_EQUIV pseudos left in MEM; unchanged.
 * Round 17 (90 -> 90, normalised 24 -> 20): Round 14 pa form (pa hoisted, ROM sl) plus greedy asm uses of pa and
 * k at the body top; b (6 refs/77) is now the spilled global instead of the x82 address. The x82 address as a
 * variable d (*(d = &b->x82[i]) = ..., with or without a "g" use in a later block to make it global): 156-164.
 * Round 18 (90 -> 2 raw, normalised 20 -> 0): (u + u) * t for the first polynomial (u gets r0 by local-alloc order,
 * u*u then shares r1 with the k product: the ROM's `adds r1, r2, #0` copy appears); the second polynomial as a
 * statement expression on the right-hand side with `t = *e` inside (A9E address computed before the t reload);
 * the x82 address is spilled by RELOAD (cheapest low register at the k muls: reload cost = refs of the pseudo in
 * that register, ties by regno), which only happens once the globals are in ROM order (hi regs cost nothing):
 * ROM order t r4, e r5, i r6, B6C r7, 0x100 ip (the first hi-reg pseudo always takes ip: call-used regs count as
 * "used so far" in global.c pass 0), b r8, k sb, 1A1C sl: explicit preheader pseudos c = 0x100 / pb = &B6C /
 * pa = &1A1C each with asm "+r" (preheader order matches the ROM's hoist order), i = 0 in 6 do-while levels,
 * B6C += in one level per arm, an asm use of b after its set (+1 ref) and the asm "r"(k) dropped.
 * The entry test through `pp = &gUnk_030019AC; asm +r` so its pointer pseudo is not CSE'd with the loop-bottom
 * load (it kept r1 busy through the preheader; the reload rotation needs r1 free at the pa load), plus an asm
 * use of pp after b's set so it lands in r1 (not r0) in block 0.
 * Left: one operand swap, ROM `adds r2, r3, r2` = (i << 1) + (b + 0x82), ours (b + 0x82) + (i << 1). Every
 * explicit form ((i << 1) + (u32)b->x82, pointer/stmt-expr/inline temps for b + 0x82, i[b->x82], ...) either
 * substitutes b by the symbol constant (pool loads, 152) or changes local-alloc order (b + 0x82 goes to r4,
 * 156-160); the struct form always expands force_operand(plus (plus b 130) (mult i 2)) base first.
 */
#include "global.h"

struct Cnt {
    u8 pad[0x34];
    s8 x34;
};

struct Bar {
    u8 pad[0x82];
    u16 x82[6];
    u16 x8E[7];
    s32 x9C[6];
};

extern struct Cnt *gUnk_030019AC;
extern struct Bar gUnk_03000A10;
extern s32 gUnk_03000B6C;
extern u32 gUnk_03001A1C;
extern u16 gUnk_03000A9E[];

void sub_08008DA0(void)
{
    u8 i;
    s32 k;
    s32 t, u;
    struct Bar *b;
    u32 *pa;
    s32 *pb;
    s32 c;

    do { k = 0x60; } while (0);
    do { do { do { do { do { do { i = 0; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
    { struct Cnt **pp = &gUnk_030019AC; asm("" : "+r"(pp));
    if (i < (*pp)->x34) {
        b = &gUnk_03000A10;
        asm("" :: "r"(pp));
        asm("" :: "r"(b));
        c = 0x100;
        asm("" : "+r"(c));
        pb = &gUnk_03000B6C;
        asm("" : "+r"(pb));
        pa = &gUnk_03001A1C;
        asm("" : "+r"(pa));
        do {
            s32 *p;
            s32 *e;
            u32 o = i << 2;
            p = b->x9C;
            e = (s32 *)(o + (u32)p);
            if (*e <= c) {
                t = *e;
                do { b->x82[i] = ({ u = c - t; (u * u * k + (u + u) * t * 0x97 + t * t * 0x97) >> 16; }); } while (0);
                gUnk_03000A9E[i] = ({ s32 v; t = *e; v = c - t; ((v * v + (v + v) * t) * 16 + t * t) >> 16; });
                *e += 3;
                if (*e > c) {
                    if (i == 5)
                        do { *pb += 0x1388; } while (0);
                    else
                        do { *pb += 1000; } while (0);
                    if (i == gUnk_030019AC->x34 - 1)
                        *pa |= 0x4300;
                }
            }
            k -= 13;
        } while (++i < gUnk_030019AC->x34);
    }
    }
}
