#include "player.h"

struct Action {
    u8 pad00[7];
    u8 x07;
};

extern u8 gUnk_030019A4;
extern u8 gUnk_03001990;
extern u8 gUnk_03001A10[];

u8 sub_08047D8C(struct Player *p, struct Action *a)
{
    s16 i;

    gUnk_030019A4 = 0;
    for (i = 0; i < 10; i++) {
        if (gUnk_03001990 & 1)
            return 0;
        if (gUnk_03001A10[i] & a->x07)
            return 1;
    }
    return 0;
}
