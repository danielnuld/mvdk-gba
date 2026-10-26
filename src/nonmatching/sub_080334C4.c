/* NONMATCHING: register allocation only (agbcc keeps &gUnk_030002B0 in a callee-saved reg across the divsi3; the ROM reloads it) */
#include "global.h"

extern s32 gUnk_030002B0[];
extern s32 gUnk_030002B8[];
extern s32 gUnk_030002C0[];
extern s32 gUnk_030002C8[];
extern s16 gUnk_03001720;
extern s16 gUnk_0300170C;

void sub_080334C4(s32 d)
{
    s32 x = gUnk_030002C0[0];
    s32 y = gUnk_030002C0[1];
    if (gUnk_030002B0[0] == x) {
        gUnk_030002C8[0] = 0;
    } else {
        gUnk_030002B8[0] = x;
        if (x < 0)
            gUnk_030002B8[0] = 0;
        if ((gUnk_030002B8[0] >> 8) + 0xF0 >= gUnk_03001720)
            gUnk_030002B8[0] = (gUnk_03001720 - 0xF0) << 8;
        gUnk_030002C8[0] = (gUnk_030002B8[0] - gUnk_030002B0[0]) / d;
    }
    if (gUnk_030002B0[1] == y) {
        gUnk_030002C8[1] = 0;
    } else {
        gUnk_030002B8[1] = y;
        if (y < 0)
            gUnk_030002B8[1] = 0;
        if ((gUnk_030002B8[1] >> 8) + 0xA0 >= gUnk_0300170C)
            gUnk_030002B8[1] = (gUnk_0300170C - 0xA0) << 8;
        gUnk_030002C8[1] = (gUnk_030002B8[1] - gUnk_030002B0[1]) / d;
    }
}
