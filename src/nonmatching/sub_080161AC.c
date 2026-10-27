/* NONMATCHING: registers only; ROM puts movs r0,#0xf before movs r4,#0xf (we swap them) around the BLDCNT/BLDALPHA stores
 * Round 4: s32/u8/s16 k plus literal *p = 0xF stores, k = 0xF inside statement expressions or comma forms: same 2 lines. CSE substitutes across modes: the HI stores take (subreg:HI k) and the subtraction takes (subreg:SI hi_pseudo), so whichever is set first ends up stored.
 * Round 7: .lreg shows u16 locals are promoted to SI, so `s32 k; u16 x` are two SI pseudos merged by CSE into the first; `u16 x = k`, chained `x = k = 0xF`, do-while(0) around the subtraction or the stores, x declared first: same 2 lines. */
/* NONMATCHING: registers only; ROM keeps two 0xF constants (r0, r4) and 0x3D42 in r6 around the BLDCNT/BLDALPHA stores Tried ~1900 type/scope/order variants of the two 0xF locals and literal/inline-param forms: the store always takes the first-set 0xF pseudo. */
#include "global.h"
#include "gba.h"

extern s8 gUnk_03000081;
extern u8 gUnk_03000080;
extern u8 gUnk_03000083;
extern u8 gUnk_03000BD4;
extern u8 gUnk_03000BD8;
extern u16 *gUnk_03000094;

s32 sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

void sub_080161AC(void)
{
    u8 v;

    if (gUnk_03000081 > 0) {
        if (gUnk_03000081 <= 6) {
            u16 *p = gUnk_03000094;
            volatile u16 *b;
            s32 k = 0xF;
            u16 x = 0xF;
            *p = x;
            b = (volatile u16 *)0x04000050;
            *b = 0x3D42;
            b++;
            *b = ((k - *p) << 8) | *p;
            v = 3;
            p[3] = 5;
            gUnk_03000083 = v;
            *(volatile u16 *)0x04000000 = 0x1F40;
            *p = x;
        }
        gUnk_03000081--;
        gUnk_03000BD4 = gUnk_03000081;
        gUnk_03000BD8 = gUnk_03000080 = 0;
        sub_08071990(0xB1, 8, 0x10, 0x40, 0, 0x80, 0);
    } else {
        sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
    }
}
