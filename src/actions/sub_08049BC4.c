#include "player.h"

struct Action {
    u8 pad_00[0x8];
    s16 x08;
};

s8 sub_08040EE8(s16 type);

/* px from p to the object in slot, + 8 */
static inline s32 sub_08049BC4_dx(struct Player *p, s8 slot)
{
    struct Player *o = &gPlayer[slot];

    return ((o->x - p->x) >> 8) + 8;
}

/* the first object of type a->x08 is more than 4 px ahead of p on the side p faces (x40: 0 = right) */
u8 sub_08049BC4(struct Player *p, struct Action *a)
{
    s8 slot = sub_08040EE8(a->x08);
    s32 d;

    if (slot < 0)
        return 0;
    d = sub_08049BC4_dx(p, slot);
    if (p->x40 == 0) {
        if (d > 4)
            return 1;
    } else if (d < -4)
        return 1;
    return 0;
}
