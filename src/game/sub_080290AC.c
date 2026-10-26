#include "global.h"

struct G {
    u8 pad0[0x1130];
    s16 x1130;
    u8 pad1132[0x16];
    s16 *x1148;
};

extern struct G *gUnk_030000FC;

void sub_0807204C(s32 a, s32 b, s32 c);

void sub_080290AC(void)
{
    sub_0807204C(gUnk_030000FC->x1148[gUnk_030000FC->x1130], 0x80, 1);
}
