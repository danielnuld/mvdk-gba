#include "global.h"

struct Unk08031C1C {
    u8 x00;
    u8 pad_01[9];
    u16 x0A;
};

extern u8 *gUnk_03000284;

void sub_08031C1C(void)
{
    s32 i;

    for (i = 0; i < 6; i++) {
        struct Unk08031C1C *e = (struct Unk08031C1C *)(gUnk_03000284 + i * 12);
        if (e->x00 != 0) {
            e->x00--;
            if ((e->x00 & 1) == 0) {
                e->x0A--;
            }
        }
    }
}
