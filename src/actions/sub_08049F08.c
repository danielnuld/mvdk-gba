#include "player.h"

/* consumes a pending flag at +0F */
u8 sub_08049F08(struct Player *p)
{
    if (*(s8 *)&p->x0F != 0) {
        p->x0F = 0;
        return 1;
    }
    return 0;
}
