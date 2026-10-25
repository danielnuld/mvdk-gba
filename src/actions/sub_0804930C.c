#include "player.h"

/* consumes flag 0x40000 of +60 together with flag 0x400 of +5C */
u8 sub_0804930C(struct Player *p)
{
    if ((p->x60 & 0x40000) && (p->x5C & 0x400)) {
        p->x60 &= ~0x40000;
        p->x5C &= ~0x400;
        return 1;
    }
    return 0;
}
