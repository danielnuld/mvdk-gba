#include "player.h"

extern u16 gUnk_030004A8[];
extern u8 gUnk_030019B0;
extern u8 gUnk_030004B4[];
extern u8 gUnk_030004DC[];
extern u16 gUnk_030004C0[];
extern u16 gUnk_030004D0[];
extern u8 gUnk_03001CF8[];

void sub_0805B828(s32 x, s32 y, s32 flag)
{
    s32 b = y;
    s32 a = x;
    u8 f = flag;

    gUnk_030004A8[gUnk_030019B0 - 1] = 0;
    gUnk_030004B4[gUnk_030019B0 - 1] = 1;
    if (f)
        gUnk_030004DC[gUnk_030019B0 - 1] = 1;
    else
        gUnk_030004DC[gUnk_030019B0 - 1] = 0;
    gUnk_030004C0[gUnk_030019B0 - 1] = a << 3;
    gUnk_030004D0[gUnk_030019B0 - 1] = b << 3;
    gUnk_03001CF8[gUnk_030019B0 - 1] = 0xFF;
}
