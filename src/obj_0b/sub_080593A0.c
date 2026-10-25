#include "player.h"

struct AnimEntry {
    u8 pad_00[0x34];
    u32 (*x34)(struct Player *);
};

u32 sub_080593A0(struct Player *o)
{
    return ((struct AnimEntry *)o->xA0)->x34(o);
}
