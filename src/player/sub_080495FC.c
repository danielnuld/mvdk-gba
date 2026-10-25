#include "player.h"

struct ActionList {
    u8 pad_00[0x8];
    u32 x08;
};

extern u8 gUnk_03001990;

u8 sub_080495FC(struct Player *p, void *a)
{
    if (gUnk_03001990 & 0x20) {
        struct Player *o = &gPlayer[p->x0B];
        if (p->x0B == -1 || !(((struct ActionList *)o->x84)->x08 & 0x1000))
            return 1;
    }
    return 0;
}
