/* NONMATCHING: [5] term (prod + x0C + (C84 - 8) + C40) gets muls r0 / ldr r1; the x0C-first form fixes that but swaps r5/r6 */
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
extern volatile s8 gUnk_03001C80;
extern u16 gUnk_03001C48;
extern volatile s8 gUnk_03001C84;
extern u16 gUnk_03001C40;

void sub_080086A4(void)
{
    s32 x = (s16)gUnk_030012A0 >> 1;
    s32 y = (s16)gUnk_03001710 >> 1;
    struct Obj *a;
    struct Obj *b;

    gUnk_03001730[2] = x;
    gUnk_03001730[0] = x;
    x += gUnk_030012A4;
    a = gUnk_03000E70.a;
    gUnk_03001730[4] = ((x * a->x22) >> 8) + a->x08 + gUnk_03001C80 - gUnk_03001C48;
    b = gUnk_03000E70.b;
    gUnk_03001730[6] = ((x * b->x22) >> 8) + b->x08;
    gUnk_03001730[3] = y;
    gUnk_03001730[1] = y;
    y += gUnk_030012EC;
    gUnk_03001730[5] = ((y * a->x24) >> 8) + a->x0C + (gUnk_03001C84 - 8) + gUnk_03001C40;
    gUnk_03001730[7] = ((y * b->x24) >> 8) + b->x0C;
}
