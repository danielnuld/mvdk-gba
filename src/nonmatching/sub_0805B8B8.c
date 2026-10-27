/* NONMATCHING: 40 diff lines (was 77). A u16 *a8 = gUnk_030004A8 local used for the two A8[i] = 0 stores gets the ROM hoisted sb, but it is loaded at function entry (ROM: in the loop preheader after the i < count test), the first branch still reloads A8 from the pool, the -1 branch keeps i*2 in r4 without the ROM adds r4, r2, #0 copy, and the final A8[i] = 0 reuses a known-0 register (strh r5) instead of movs r0, #0. LC-label padding (unused static inline) has no effect here */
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
    u16 *a8 = gUnk_030004A8;

    for (i = 0; i < gUnk_030019B0; i++) {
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
    }
}
