/* NONMATCHING: registers only now (p[1] clamp layout fixed: if (t <= 0) / else if / else, (y + 0xA0) then -= e); ROM gives the D38 address r4 and x,y r5,r6 (ours x,y r4,r5, D38 r6, so p/trio r6/r3 vs ROM r3/r4) and loads the table address before the index shift */
#include "global.h"

struct Obj {
    u8 pad00[8];
    s32 x08;
    s32 x0C;
    u8 pad10[0x12];
    s16 x22;
    s16 x24;
};

struct Trio {
    struct Obj *o0;
    u8 pad[4];
    struct Obj *o8;
    struct Obj *oC;
};

struct XY { s16 x; s16 y; };

extern u16 gUnk_030012A0;
extern u16 gUnk_03001710;
extern u16 gUnk_03001730[];
extern s16 gUnk_030012A4;
extern struct Trio gUnk_03000E70;
extern s16 gUnk_030012EC;
extern s16 gUnk_0300170C;
extern u16 gUnk_03000D38;
extern struct XY gUnk_0807C118[];
extern u32 gUnk_030019A0;
extern s16 gUnk_03001720;
extern u16 gUnk_03001C48;
extern u16 gUnk_03001C40;
extern u16 gUnk_030009E0;

void sub_080084A4(void)
{
    s32 x = (s16)gUnk_030012A0 >> 1;
    s32 y = (s16)gUnk_03001710 >> 1;
    u16 *p;
    s32 t;
    u16 e;

    if (gUnk_03000D38 != 0x5A) {
        x += *(s16 *)((u32)gUnk_0807C118 + gUnk_03000D38 * 4);
        y += *(s16 *)((u32)gUnk_0807C118 + 2 + gUnk_03000D38 * 4);
        gUnk_03000D38 += 1;
        if (gUnk_03000D38 == 0x5A)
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
    p = gUnk_03001730;
    p[2] = x;
    p[3] = y;
    x += gUnk_030012A4;
    p[0] = ((x * gUnk_03000E70.o0->x22) >> 8) + gUnk_03000E70.o0->x08;
    p[4] = ((x * gUnk_03000E70.o8->x22) >> 8) + gUnk_03000E70.o8->x08 - gUnk_03001C48;
    p[6] = ((x * gUnk_03000E70.oC->x22) >> 8) + gUnk_03000E70.oC->x08;
    t = (s16)(y - ((e = gUnk_030009E0) - 0xA0));
    if (t <= 0)
        t = 0;
    else if (t > 0xA0)
        t = 0xA0;
    else
        t = y + 0xA0, t -= e;
    p[1] = t;
    y += gUnk_030012EC;
    p[5] = ((y * gUnk_03000E70.o8->x24) >> 8) + (gUnk_03000E70.o8->x0C - 0x38) + gUnk_03001C40;
    p[7] = ((y * gUnk_03000E70.oC->x24) >> 8) + gUnk_03000E70.oC->x0C;
}
