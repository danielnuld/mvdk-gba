/* NONMATCHING: 20 diff lines (was 30) with an address-taken label (tricks.txt form) after j = i >> 16: j becomes a global pseudo, and 5 nested do { } while (0) around the i updates raise i above j, so i r4 / j r5 as in the ROM. Left: the label makes the -1 argument (movs r2,#1; rsbs) move to the top of the body, z=0/d swap r6/r7, r/temps r0/r1 after the call. Without the label j is block-local and local-alloc gives it r4 first. Round 11: separate t = i (copy) then t <<= 16 with do-while on the increment gives t r4 / j r5 but the sum (t + 0x10000) is tied to t by local-alloc combine_regs, so i conflicts with r4 and lands in r2. Earlier (round 9): do-while(0) on i (up to 3 levels), a separate t = i << 16 (gets r4 with do-while but i then lands in r2), (s16)i at one use. u16 i with (s16) casts: i not shifted in place (adds r1, r5, #1).
 * Round 12: the label's side effect is that combine no longer folds the -1 pseudo into the r2 argument move (it gets r2 by local-alloc at the label); asm("" :: "r"(j)) right after the label restores the -1 but j then acts block-local again (i r5 / j r4); statements after the label, label after the call, 0-12 nesting levels on i/j: best stays 18-20. */
#include "player.h"

struct Pos {
    s32 x;
    u8 pad[20];
};

struct Sel {
    u8 pad[0x10];
    s16 x10;
};

extern struct Sel gUnk_03000B90;
extern u8 *gUnk_03000D88;
extern struct Pos *gUnk_03000D78;
extern struct Player *gUnk_03000DA0[];
extern u16 gUnk_030009E0;

u8 sub_08038DF4(u32, u32, u32, u16, u16, u32);
void sub_0802C938(void)
{
    s32 i;
    for (i = 0; (s16)i < gUnk_03000D88[gUnk_03000B90.x10];) {
        u32 z = 0;
        u8 r;
        struct Player **d = gUnk_03000DA0;
        s32 j;
        do { do { do { do { do { i <<= 16; } while (0); } while (0); } while (0); } while (0); } while (0);
        j = i >> 16;
        asm("" :: "X"(&&L)); L: ;
        r = sub_08038DF4(0xFF, 0xAB, -1, (gUnk_03000D78[j].x >> 8) + 0xC, gUnk_030009E0 - 8, z);
        d[j] = &gPlayer[r];
        do { do { do { do { do { i = (u32)(i + 0x10000) >> 16; } while (0); } while (0); } while (0); } while (0); } while (0);
    }
}
