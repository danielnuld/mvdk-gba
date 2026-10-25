#include "player.h"

s32 sub_0804F1C0(s32 y);

/* on a hit, snaps y to one pixel above its 8-pixel tile row */
u8 sub_0804A050(struct Player *p)
{
    if (sub_0804F1C0(p->y) != 0) {
        p->y = (p->y & ~0x7FF) - 0x100;
        return 1;
    }
    return 0;
}
