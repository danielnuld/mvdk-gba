#include "global.h"

extern s32 gUnk_030002B8[2];
extern s32 gUnk_030002B0[2];
extern s32 gUnk_030002C8[2];
extern u16 gUnk_030012A0;
extern u16 gUnk_03001710;

void sub_08033440(void);

s32 sub_08033658(void)
{
    u32 n = 0;
    s32 dx;
    s32 dy;
    s32 a;
    s32 b;
    {
        s32 *pa = gUnk_030002B8, *pb = gUnk_030002B0;
        a = pa[0];
        b = pb[0];
    }
    dx = a - b;
    dx = dx < 0 ? b - a : dx;
    dy = gUnk_030002B8[1] - gUnk_030002B0[1];
    if (dy < 0)
        dy = gUnk_030002B0[1] - gUnk_030002B8[1];
    if (b != a) {
        s32 l = gUnk_030002C8[0];
        if (l < 0)
            l = -l;
        if (dx > l && dx > 0xFF) {
            gUnk_030002B0[0] = b + gUnk_030002C8[0];
            goto next;
        }
        gUnk_030002B0[0] = a;
    }
    n = 1;
next:
    {
        s32 b = gUnk_030002B0[1];
        s32 a = gUnk_030002B8[1];
        if (b != a) {
            s32 l = gUnk_030002C8[1];
            if (l < 0)
                l = -l;
            if (dy > l && dy > 0xFF) {
                gUnk_030002B0[1] = b + gUnk_030002C8[1];
                goto done;
            }
            do { do { gUnk_030002B0[1] = a; } while (0); } while (0);
        }
        n++;
    }
done:
    {
    u16 x = (u32)gUnk_030002B0[0] >> 7;
    u16 y = (u32)gUnk_030002B0[1] >> 7;
    gUnk_030012A0 = x;
    gUnk_03001710 = y;
    }
    sub_08033440();
    {
    u8 r = 0;
    if (n == 2)
        r = 1;
    return r;
    }
}
