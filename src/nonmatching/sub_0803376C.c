/* NONMATCHING: registers only. No a/d locals (d and the compare/stores read the globals, b local): the second half (f r4, &gUnk_03001710 r3) now matches; left: ROM keeps r in r6 and &gUnk_030002B8 in ip (ours swapped) and stores the loaded B8[1] (r3) at gUnk_030002B0[1] = B8[1] where ours reloads it. An a local for that store fixes r/ip but breaks the second half (allocation order of f and the two addresses). */
#include "global.h"

extern s32 gUnk_030002B8[2];
extern s32 gUnk_030002B0[2];
extern s32 gUnk_030002C8[2];
extern u16 gUnk_03001710;
extern u16 gUnk_0300170C;
extern u16 gUnk_030012F4;

u32 sub_0803376C(void)
{
    u32 r = 0;
    u32 f;
    s32 d = gUnk_030002B8[1] - gUnk_030002B0[1];
    s32 b = gUnk_030002B0[1];
    s32 v;
    if (d < 0)
        d = gUnk_030002B0[1] - gUnk_030002B8[1];
    if (b != gUnk_030002B8[1]) {
        s32 l = gUnk_030002C8[1];
        if (l < 0)
            l = -l;
        if (d > l && d > 0xFF) {
            gUnk_030002B0[1] = b + gUnk_030002C8[1];
            goto done;
        }
        gUnk_030002B0[1] = gUnk_030002B8[1];
    }
    r = 1;
done:
    v = (gUnk_030002B0[1] << 9) >> 16;
    f = 0;
    gUnk_03001710 = v;
    if (v < 0) {
        gUnk_03001710 = 0;
        f = 1;
    }
    if (((s16)gUnk_03001710 >> 1) + 0xA0 >= *(s16 *)&gUnk_0300170C) {
        gUnk_03001710 = (gUnk_0300170C - 0xA0) * 2;
        f = 1;
    }
    gUnk_030012F4 = (s16)gUnk_03001710 >> 1;
    if (f != 0) {
        gUnk_030002B0[1] = gUnk_030002B8[1] = (s16)gUnk_03001710 << 7;
        gUnk_030002C8[1] = 0;
        return 1;
    }
    return r;
}
