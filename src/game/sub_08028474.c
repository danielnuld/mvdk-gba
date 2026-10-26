#include "global.h"

struct E {
    u8 pad0[0xBC];
    void *xBC;
    u8 padC0[0xC];
};

struct G {
    u8 pad[0x1120];
    s32 x1120;
    void *x1124;
    struct E *x1128;
    u16 x112C;
    u16 x112E;
};

extern struct G *gUnk_030000FC;
extern struct E gUnk_080799F0[];

void sub_08028474(s32 a)
{
    gUnk_030000FC->x1120 = a;
    if (gUnk_030000FC->x1128 == 0)
        gUnk_030000FC->x1124 = 0;
    else
        gUnk_030000FC->x1124 = gUnk_030000FC->x1128->xBC;
    gUnk_030000FC->x1128 = &gUnk_080799F0[gUnk_030000FC->x1120];
    gUnk_030000FC->x112C = 1;
    gUnk_030000FC->x112E = 1;
}
