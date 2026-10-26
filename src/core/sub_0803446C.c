#include "global.h"

extern s32 gUnk_030002B0[];
extern s32 gUnk_030002B8[];
extern s32 gUnk_030002C8[];
extern s16 gUnk_0300170C;

void sub_0803446C(s32 y, s32 d)
{
    if (gUnk_030002B0[1] == y) {
        gUnk_030002C8[1] = 0;
    } else {
        s32 a = gUnk_030002B8[1];
        s32 diff = a - y;
        if (diff >= 0 ? diff > 0xFF : y - a > 0xFF) {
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
}
