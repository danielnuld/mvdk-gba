/* NONMATCHING: registers: ROM hoists gUnk_030004A8 (sb) and gUnk_030004D0 (r8) out of the loop and keeps the id pointer in r6; ours differ. */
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
                            gUnk_030004A8[i] = 0;
                        }
                    } else if (px - dx > 0x1F) {
                        gUnk_03001CF8[i] = sub_08038DF4(0x14, 0xBC, 1, gUnk_030004C0[i] + 8, gUnk_030004D0[i] - 0x10, 0);
                        gUnk_030004A8[i] = 0;
                    }
                }
            }
        }
    }
}
