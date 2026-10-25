#include "player.h"

void sub_0802BC64(u8, u32);

u8 sub_080497A0(struct Player *p)
{
    if (p->x35 != 0) {
        sub_0802BC64(p->x35 - 1, 1);
        p->x35 = 0;
        return 1;
    }
    return 0;
}
