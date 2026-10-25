#include "player.h"

struct Action {
    u8 pad_00[0x7];
    u8 x07;
    u8 pad_08[0x4];
    s16 x0C;
    u8 pad_0E[0xE];
    u32 x1C;
};

extern u8 gUnk_030019A4;
extern u8 gUnk_03001944;
extern u8 gUnk_03001A10[];

u8 sub_08044124(struct Player *p, struct Action *a)
{
    s16 i, j;

    gUnk_030019A4 = 0;
    j = gUnk_03001944 - 1;
    for (i = 0; i < a->x0C; i++, j--) {
        if (j < 0)
            j = 9;
        if (a->x1C & 2) {
            if (!(gUnk_03001A10[j] & a->x07))
                return 1;
        } else if (a->x1C & 4) {
            if (gUnk_03001A10[j] & a->x07)
                return 1;
        } else if (gUnk_03001A10[j] == a->x07) {
            return 1;
        }
    }
    return 0;
}
