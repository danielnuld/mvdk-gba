#include "global.h"

struct Obj {
    u8 pad00[8];
    s32 x08;
    s32 x0C;
    u8 pad10[0x12];
    s16 x22;
    s16 x24;
};

struct Pair {
    u8 pad[8];
    struct Obj *a;
    struct Obj *b;
};

extern u16 gUnk_030012A0;
extern u16 gUnk_03001710;
extern u16 gUnk_03001730[];
extern s16 gUnk_030012A4;
extern struct Pair gUnk_03000E70;
extern s16 gUnk_030012EC;
extern s16 gUnk_0300170C;
extern u16 gUnk_03000D38;
struct XY { s16 x; s16 y; };
extern s16 gUnk_0807C118[][2];
extern u32 gUnk_030019A0;
extern s16 gUnk_03001720;
extern u8 gUnk_030009D0;
extern u16 gUnk_03001724;
extern s32 gUnk_03000D60;
extern s32 gUnk_03000D64;
extern u16 gUnk_030009E0;

void sub_08008330(void)
{
    s32 x = (s16)gUnk_030012A0 >> 1;
    s32 y = (s16)gUnk_03001710 >> 1;
    s16 *p;
    u16 *pv = &gUnk_03000D38;

    if (*pv != 0x5A) {
        x += gUnk_0807C118[*pv][0];
        y += gUnk_0807C118[*pv][1];
        *pv += 1;
        if (*pv == 0x5A)
            gUnk_030019A0 &= 0xDFFFFFFF;
        if (x < 0)
            x = 0;
        if (x + 0xF0 >= gUnk_03001720)
            x = gUnk_03001720 - 0xF0;
        if (y < 0)
            y = 0;
        if ((y >> 1) + 0xA0 >= gUnk_0300170C)
            y = gUnk_0300170C - 0xA0;
    }
    if (gUnk_030009D0 & 0x18) {
        s32 t, m;
        gUnk_03001730[0] = gUnk_03001724 - (gUnk_03000D60 >> 8);
        t = y - (gUnk_03000D64 >> 8);
        m = -0xA0;
        p = (s16 *)gUnk_03001730;
        if (t < m)
            p[1] = m;
        else
            p[1] = t;
    } else {
        gUnk_03001730[0] = x;
        gUnk_03001730[1] = y;
        p = (s16 *)gUnk_03001730;
    }
    p[2] = x;
    p[3] = y;
    x += gUnk_030012A4;
    p[4] = ((x * gUnk_03000E70.a->x22) >> 8) + gUnk_03000E70.a->x08;
    p[6] = ((x * gUnk_03000E70.b->x22) >> 8) + gUnk_03000E70.b->x08;
    {
        s32 g = gUnk_030009E0;
        s32 t = (s16)(y + 0xA0 - g);
        s32 v;
        if (t <= 0)
            v = 0;
        else if (t > 0xB0)
            v = 0xB0;
        else
            v = y - (g - 0xA0);
        p[5] = v;
    }
    y += gUnk_030012EC;
    p[7] = ((y * gUnk_03000E70.b->x24) >> 8) + gUnk_03000E70.b->x0C;
}
