#include "player.h"

struct Action {
    u8 pad_00[0x4];
    s16 x04;  /* radius in px */
    u8 pad_06[0x2];
    s16 x08;  /* object type */
};

/* the action list's center offset (px) */
struct ActionList {
    u8 x00;
    u8 x01;
    u8 x02;
};

s8 sub_08040EE8(s16 type);

/* squared distance in px between the centers of two objects (position + the action list's +1/+2) */
static inline s32 sub_08047FD4_dist2(struct Player *p, s8 slot)
{
    struct Player *o = &gPlayer[slot];
    struct ActionList *l1 = (struct ActionList *)p->x84;
    s32 x1 = (p->x >> 8) + l1->x01;
    s32 y1 = (p->y >> 8) + l1->x02;
    struct ActionList *l2 = (struct ActionList *)o->x84;
    s32 x2 = (o->x >> 8) + l2->x01;
    s32 y2 = (o->y >> 8) + l2->x02;

    return (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2);
}

/* the first object of type a->x08 is within a->x04 px of p */
u8 sub_08047FD4(struct Player *p, struct Action *a)
{
    s8 slot = sub_08040EE8(a->x08);

    if (slot < 0 || sub_08047FD4_dist2(p, slot) > a->x04 * a->x04)
        return 0;
    return 1;
}
