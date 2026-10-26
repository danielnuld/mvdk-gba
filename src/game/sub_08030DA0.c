#include "global.h"

struct Spr {
    u8 pad[0x48];
};

extern struct Spr *gUnk_030001D8;
extern s32 gUnk_030001D0;

void sub_08030868(struct Spr *s, s32 i, s32 a);

void sub_08030DA0(s32 a)
{
    s32 i;
    for (i = 0; i < gUnk_030001D0; i++)
        sub_08030868(&gUnk_030001D8[i], i, a);
}
