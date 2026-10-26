#include "player.h"

extern u16 gUnk_03000484[];
extern u8 gUnk_030019E8;
extern u8 gUnk_0300048A[];
extern u8 gUnk_0300049E[];
extern u8 gUnk_030004A1;
extern u16 gUnk_03000490[];
extern u16 gUnk_03000498[];
extern u8 gUnk_03001CF0[];

void sub_0805B5DC(s32 x, s32 y, s32 flag)
{
    s32 b = y;
    s32 a = x;
    u8 f = flag;

    gUnk_03000484[gUnk_030019E8 - 1] = 0;
    gUnk_0300048A[gUnk_030019E8 - 1] = 1;
    if (f)
        gUnk_0300049E[gUnk_030019E8 - 1] = 1;
    else
        gUnk_0300049E[gUnk_030019E8 - 1] = 0;
    gUnk_030004A1 = 0;
    gUnk_03000490[gUnk_030019E8 - 1] = a << 3;
    gUnk_03000498[gUnk_030019E8 - 1] = b << 3;
    gUnk_03001CF0[gUnk_030019E8 - 1] = 0xFF;
}
