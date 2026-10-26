#include "global.h"

struct Spr {
    u8 pad_00[0x38];
    s16 x38;
    s16 x3A;
    u8 pad_3C[8];
    u32 x44;
};

extern struct Spr *gUnk_030001D8;
extern s32 gUnk_030001D0;

u32 sub_08030DE8(void)
{
    struct Spr *s = gUnk_030001D8;
    s32 i;
    for (i = 0; i < gUnk_030001D0; i++, s++) {
        if (s->x44 - 0x33 > 2)
            return 0;
        if (s->x44 == 0x33 && s->x3A < s->x38)
            return 0;
    }
    return 1;
}
