#include "player.h"

struct Action {
    u8 pad00[7];
    u8 x07;
    u8 pad08[4];
    s16 x0C;
};

extern u8 gUnk_030019A4;
extern u8 gUnk_030019F4;
extern u8 gUnk_03001A10[];

u8 sub_08049D38(struct Player *p, struct Action *a)
{
    s16 i;

    gUnk_030019A4 = 0;
    if (p->x54 < a->x0C) {
        if (gUnk_030019F4 == a->x07)
            return 1;
        for (i = 0; i < 10; i++) {
            if (gUnk_03001A10[i] == a->x07)
                return 1;
        }
    }
    return 0;
}
