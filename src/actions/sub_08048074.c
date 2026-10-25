#include "player.h"

/* x <= 0: at or past the left edge */
u8 sub_08048074(struct Player *p)
{
    if (p->x <= 0)
        return 1;
    return 0;
}
