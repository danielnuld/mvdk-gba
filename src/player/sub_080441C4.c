#include "player.h"

struct Action {
    u8 pad_00[0x7];
    u8 x07;
    u8 pad_08[0x14];
    u32 x1C;
};

extern u8 gUnk_030019A4;
extern u8 gUnk_03001A10[];

u8 sub_080441C4(struct Player *p, struct Action *a)
{
    s16 i;

    gUnk_030019A4 = 0;
    for (i = 0; i < 10; i++) {
        if (a->x1C & 2) {
            if (!(gUnk_03001A10[i] & a->x07))
                return 1;
        } else if (a->x1C & 4) {
            if (gUnk_03001A10[i] & a->x07)
                return 1;
        } else if (gUnk_03001A10[i] == a->x07) {
            return 1;
        }
    }
    return 0;
}
