#include "player.h"

struct AnimEntry {
    u8 pad_00[0x34];
    u32 (*x34)(struct Player *);
};

extern struct Player *gUnk_030019AC;

u32 sub_0806CCF0(struct Player *o)
{
    ((struct AnimEntry *)o->xA0)->x34(o);
    if (gUnk_030019AC->y > 0x8000)
        gUnk_030019AC->y = 0x7F00;
}
