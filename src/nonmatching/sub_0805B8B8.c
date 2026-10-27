/* NONMATCHING: 32 diff lines (was 40). An explicit entry test `if (i < n) { a8 = gUnk_030004A8; do {...} while (++i < n); }`
 * puts the a8 load in the preheader like the ROM's sb. Left: the first branch (and the -1 branch's ++) still load A8 from
 * the pool (ROM: sb; using a8 there instead is worse, every combination tried), the -1 branch keeps i*2 in r4 without the
 * ROM's adds r4, r2, #0 copy, and the final a8[i] = 0 reuses the known-0 r5 instead of movs r0, #0.
 * With globals only, loop.c refuses to hoist A8 (-dL: insn 50 savings 2, life 4; 13*2*4 < 173 insns), so the ROM's
 * hoisted sb probably came from more separate A8 loads or a longer life.
 * Round 11: a8 = gUnk_030004A8 inside the loop body is never hoisted (149 when used everywhere, 79 otherwise); all-global with a plain for/do loop: 77; a8 in the first branch or the -1 branch ++: 62/77. */
#include "player.h"

extern u8 gUnk_030019B0;
extern u32 gUnk_03001A1C;
extern u16 gUnk_030004A8[];
extern u8 gUnk_030004B4[];
extern u16 gUnk_030004C0[];
extern u16 gUnk_030004D0[];
extern s8 gUnk_03001CF8[];
extern struct Player *gUnk_030019AC;

u8 sub_08038DF4(u32, u32, u32, u16, u16, u32);

void sub_0805B8B8(void)
{
    u8 i;
    u16 *a8;

    i = 0;
    if (i < gUnk_030019B0) {
        a8 = gUnk_030004A8;
        do {
            if (gUnk_03001A1C & 0x2000) {
                if (gUnk_030004B4[i] != 0) {
                    gUnk_030004A8[i]++;
                    if (gUnk_030004A8[i] > i * 60) {
                        s32 px;
                        s32 dx;

                        gUnk_030004B4[i] = 0;
                        gUnk_030004A8[i] = 0;
                        dx = gUnk_030019AC->x >> 8;
                        px = (s16)gUnk_030004C0[i];
                        if (dx > px) {
                            if (dx - px > 0xF)
                                gUnk_03001CF8[i] = sub_08038DF4(0x14, 0xBC, 0, gUnk_030004C0[i] + 8, gUnk_030004D0[i] - 0x10, 0);
                        } else if (px - dx > 0x1F) {
                            gUnk_03001CF8[i] = sub_08038DF4(0x14, 0xBC, 1, gUnk_030004C0[i] + 8, gUnk_030004D0[i] - 0x10, 0);
                        }
                    }
                } else if (gUnk_03001CF8[i] == -1) {
                    s32 t = gUnk_030004A8[i] + 1;

                    gUnk_030004A8[i] = t;
                    if ((u16)t > 0x78) {
                        s32 px;
                        s32 dx;

                        dx = gUnk_030019AC->x >> 8;
                        px = (s16)gUnk_030004C0[i];
                        if (dx > px) {
                            if (dx - px > 0xF) {
                                gUnk_03001CF8[i] = sub_08038DF4(0x14, 0xBC, 0, gUnk_030004C0[i] + 8, gUnk_030004D0[i] - 0x10, 0);
                                a8[i] = 0;
                            }
                        } else if (px - dx > 0x1F) {
                            gUnk_03001CF8[i] = sub_08038DF4(0x14, 0xBC, 1, gUnk_030004C0[i] + 8, gUnk_030004D0[i] - 0x10, 0);
                            a8[i] = 0;
                        }
                    }
                }
            }
        } while (++i < gUnk_030019B0);
    }
}
