#include "global.h"

struct S6388 { u16 x0, x2, x4, x6, x8; s16 xA; };

extern struct S6388 *gUnk_0807820C;
extern u16 gUnk_03001720, gUnk_0300170C, gUnk_030012A4, gUnk_030012EC, gUnk_030012E4;

void sub_08006388(void)
{
    struct S6388 *p = gUnk_0807820C;
    if (p->xA != 0) {
        gUnk_03001720 = p->x4;
        gUnk_0300170C = p->x6;
        gUnk_030012A4 = p->x0;
        gUnk_030012EC = p->x2;
        gUnk_030012E4 = p->x8;
    }
}
