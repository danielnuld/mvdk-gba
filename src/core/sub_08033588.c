#include "global.h"

extern s32 gUnk_030002B0[];
extern s32 gUnk_030002B8[];
extern s32 gUnk_030002C8[];
extern s16 gUnk_03001720;
extern s16 gUnk_0300170C;

void sub_08033588(s32 x, s32 y, s32 d)
{
    if (gUnk_030002B0[0] == x) {
        gUnk_030002C8[0] = 0;
        gUnk_030002B8[0] = x;
    } else {
        gUnk_030002B8[0] = x;
        if (x < 0)
            gUnk_030002B8[0] = 0;
        if ((gUnk_030002B8[0] >> 8) + 0xF0 >= gUnk_03001720)
            gUnk_030002B8[0] = (gUnk_03001720 - 0xF0) << 8;
        if (gUnk_030002B8[0] - gUnk_030002B0[0] > 0)
            gUnk_030002C8[0] = d;
        else
            gUnk_030002C8[0] = -d;
    }
    if (gUnk_030002B0[1] == y) {
        gUnk_030002C8[1] = 0;
        gUnk_030002B8[1] = y;
    } else {
        gUnk_030002B8[1] = y;
        if (y < 0)
            gUnk_030002B8[1] = 0;
        if ((gUnk_030002B8[1] >> 8) + 0xA0 >= gUnk_0300170C)
            gUnk_030002B8[1] = (gUnk_0300170C - 0xA0) << 8;
        if (gUnk_030002B8[1] - gUnk_030002B0[1] > 0)
            gUnk_030002C8[1] = d;
        else
            gUnk_030002C8[1] = -d;
    }
}
