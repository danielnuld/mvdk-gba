#include "player.h"

/* consumes flag 0x40000 of +60 */
u8 sub_080491C8(struct Player *p)
{
    if (p->x60 & 0x40000) {
        p->x60 &= ~0x40000;
        return 1;
    }
    return 0;
}
