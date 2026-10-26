/* NONMATCHING: registers only (d/a/b allocation and flag reg in the tail) */
#include "global.h"

extern s32 gUnk_030002B8[2];
extern s32 gUnk_030002B0[2];
extern s32 gUnk_030002C8[2];
extern u16 gUnk_03001710;
extern u16 gUnk_0300170C;
extern u16 gUnk_030012F4;

void sub_08033440(void);

u32 sub_0803376C(void)
{
    u32 r = 0;
    u32 f;
    s32 d = gUnk_030002B8[1] - gUnk_030002B0[1];
    s32 a = gUnk_030002B8[1];
    s32 b = gUnk_030002B0[1];
    s32 v;
    if (d < 0)
        d = b - a;
    if (b != a) {
        s32 l = gUnk_030002C8[1];
        if (l < 0)
            l = -l;
        if (d > l && d > 0xFF) {
            gUnk_030002B0[1] = b + gUnk_030002C8[1];
            goto done;
        }
        gUnk_030002B0[1] = a;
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
