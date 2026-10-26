/* NONMATCHING: registers only (B0 ptr r6 vs r5, dy r5 vs r6; extra copy of a) */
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
    s32 dx, dy;
    u16 x, y;
    u8 r;
    dx = gUnk_030002B8[0] - gUnk_030002B0[0];
    dx = dx < 0 ? gUnk_030002B0[0] - gUnk_030002B8[0] : dx;
    dy = gUnk_030002B8[1] - gUnk_030002B0[1];
    if (dy < 0)
        dy = gUnk_030002B0[1] - gUnk_030002B8[1];
    {
        s32 a = gUnk_030002B8[0];
        s32 b = gUnk_030002B0[0];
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
    }
next:
    {
        s32 a = gUnk_030002B8[1];
        s32 b = gUnk_030002B0[1];
        if (b != a) {
            s32 l = gUnk_030002C8[1];
            if (l < 0)
                l = -l;
            if (dy > l && dy > 0xFF) {
                gUnk_030002B0[1] = b + gUnk_030002C8[1];
                goto done;
            }
            gUnk_030002B0[1] = a;
        }
        n++;
    }
done:
    x = (u32)gUnk_030002B0[0] >> 7;
    y = (u32)gUnk_030002B0[1] >> 7;
    gUnk_030012A0 = x;
    gUnk_03001710 = y;
    sub_08033440();
    r = 0;
    if (n == 2)
        r = 1;
    return r;
}
