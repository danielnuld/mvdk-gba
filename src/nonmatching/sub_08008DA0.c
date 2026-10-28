/* NONMATCHING: 122 -> 100 (round 10). Round 9's base-pointer form (b = &gUnk_03000A10 after the entry test, i << 2 +
 * b->x9C) plus the first polynomial in a statement expression `b->x82[i] = ({ u = 0x100 - t; ... });` puts the x82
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

    do { k = 0x60; } while (0);
    do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { i = 0; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
    if (i < gUnk_030019AC->x34) {
        b = &gUnk_03000A10;
        do {
            s32 *p;
            s32 *e;
            u32 *pa = &gUnk_03001A1C;
            u32 o = i << 2;
            asm("" :: "r"(pa));
            asm("" : "+r"(pa));
            p = b->x9C;
            asm("" :: "r"(k));
            e = (s32 *)(o + (u32)p);
            if (*e <= 0x100) {
                t = *e;
                do { b->x82[i] = ({ u = 0x100 - t; (u * u * k + u * 2 * t * 0x97 + t * t * 0x97) >> 16; }); } while (0);
                t = *e;
                { s32 v = 0x100 - t; gUnk_03000A9E[i] = ((v * v + t * v * 2) * 16 + t * t) >> 16; }
                *e += 3;
                if (*e > 0x100) {
                    if (i == 5)
                        gUnk_03000B6C += 0x1388;
                    else
                        gUnk_03000B6C += 1000;
                    if (i == gUnk_030019AC->x34 - 1)
                        *pa |= 0x4300;
                }
            }
            k -= 13;
        } while (++i < gUnk_030019AC->x34);
    }
}
