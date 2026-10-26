#include "global.h"

extern s32 gUnk_030002B8[2];
extern s32 gUnk_030002B0[2];
extern s32 gUnk_030002C8[2];
extern u16 gUnk_030012A0;
extern u16 gUnk_03001710;

void sub_08033440(void);

u32 sub_08033704(void)
{
    u32 r = 0;
    s32 d = gUnk_030002B8[0] - gUnk_030002B0[0];
    s32 a = gUnk_030002B8[0];
    s32 b = gUnk_030002B0[0];
    u16 x, y;
    if (d < 0)
        d = b - a;
    if (b != a) {
        s32 l = gUnk_030002C8[0];
        if (l < 0)
            l = -l;
        if (d > l && d > 0xFF) {
            gUnk_030002B0[0] = b + gUnk_030002C8[0];
            goto done;
        }
        gUnk_030002B0[0] = a;
    }
    r = 1;
done:
    x = (u32)gUnk_030002B0[0] >> 7;
    y = (u32)gUnk_030002B0[1] >> 7;
    gUnk_030012A0 = x;
    gUnk_03001710 = y;
    sub_08033440();
    return r;
}
