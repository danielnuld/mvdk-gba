#include "player.h"

struct AnimEntry;

extern struct Player *gUnk_030019AC;
extern u8 gUnk_030003AD;
extern struct AnimEntry gUnk_080B77F4[];

void sub_0804A644(struct Player *p, s16 a, u8 b, u8 c, struct AnimEntry *e);

#define SET(n) sub_0804A644(p, n, gUnk_030019AC->x40, gUnk_030003AD, gUnk_080B77F4)

void sub_0804FE6C(struct Player *p)
{
    if (p->x60 & 0x40000) {
        if (p->x60 & 0x10000)
            SET(0x18);
        else
            SET(0x17);
    } else if (p->x5C & 0x800) {
        if (p->x60 & 0x10000)
            SET(0x14);
        else if (p->x60 & 0x20000)
            SET(0x15);
        else if (p->x60 & 0x80000)
            SET(0x16);
        else
            SET(0x13);
    } else if (p->x5C & 0x400) {
        if (p->x60 & 0x10000)
            SET(0x14);
        else if (p->x60 & 0x20000)
            SET(0x15);
        else if (p->x60 & 0x80000)
            SET(0x16);
        else
            SET(0x13);
    }
    p->y = gUnk_030019AC->y;
    p->x5C &= ~0xC00;
    p->x60 &= ~0xD0000;
}
