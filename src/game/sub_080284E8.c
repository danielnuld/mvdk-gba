#include "global.h"

struct G {
    u8 pad0[0x1124];
    s32 x1124;
    u8 pad1128[4];
    u16 x112C;
    u16 x112E;
    s16 x1130;
    s16 x1132;
    u8 pad1134[4];
    s16 x1138;
    u8 pad113A[4];
    u16 x113E;
    u16 x1140;
};

struct B {
    u8 pad:5;
    u8 f:1;
    u8 rest:2;
};

extern struct G *gUnk_030000FC;
extern u16 gUnk_03001708;
extern u16 gKeysPressed;
extern u32 *gUnk_080788FC;

void sub_080720AC(void);
void sub_08071C24(void);
void sub_0807220C(u32 a);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

void sub_080284E8(void)
{
    s32 dir = 0;
    s16 *p;
    s16 lim;

    if (gUnk_03001708 & 0x20)
        dir = -1;
    else if (gUnk_03001708 & 0x10)
        dir = 1;
    if (gKeysPressed & 8) {
        sub_080720AC();
        sub_08071C24();
    }
    if (dir != 0) {
        switch (gUnk_030000FC->x1124) {
        case 0:
            lim = 2;
            p = &gUnk_030000FC->x1138;
            break;
        case 1:
            lim = gUnk_030000FC->x1140;
            p = &gUnk_030000FC->x1130;
            break;
        case 2:
            lim = gUnk_030000FC->x113E;
            p = &gUnk_030000FC->x1132;
            break;
        }
        *p += dir;
        if (*p < 0)
            *p = lim - 1;
        else if (*p >= lim)
            *p = 0;
        gUnk_030000FC->x112E = 1;
        gUnk_030000FC->x112C = 1;
        ((struct B *)gUnk_080788FC)->f = gUnk_030000FC->x1138 & 1;
        sub_0807220C((*gUnk_080788FC << 26) >> 31);
        sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
    }
}
