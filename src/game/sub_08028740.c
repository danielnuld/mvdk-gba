#include "global.h"

struct G {
    u8 pad0[0x1124];
    s32 x1124;
    u8 pad1128[4];
    u16 x112C;
    u16 x112E;
    u8 pad1130[4];
    s16 x1134;
    s16 x1136;
    u8 pad1138[2];
    u16 x113A;
};

struct B {
    u8 pad:3;
    u8 f:2;
    u8 rest:3;
};

extern struct G *gUnk_030000FC;
extern u16 gUnk_03001708;
extern u32 *gUnk_080788FC;

void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

void sub_08028740(void)
{
    s32 dir = 0;
    s16 *p;
    s16 lim;

    if (gUnk_03001708 & 0x20)
        dir = -1;
    else if (gUnk_03001708 & 0x10)
        dir = 1;
    if (dir != 0) {
        switch (gUnk_030000FC->x1124) {
        case 0:
            lim = 2;
            p = &gUnk_030000FC->x1136;
            break;
        case 1:
            lim = gUnk_030000FC->x113A;
            p = &gUnk_030000FC->x1134;
            break;
        }
        *p += dir;
        if (*p < 0)
            *p = lim - 1;
        else if (*p >= lim)
            *p = 0;
        gUnk_030000FC->x112E = 1;
        gUnk_030000FC->x112C = 1;
        ((struct B *)gUnk_080788FC)->f = gUnk_030000FC->x1136 & 3;
        sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
    }
}
