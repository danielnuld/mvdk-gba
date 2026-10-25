#include "player.h"

extern s16 gUnk_030012E4;

u8 sub_08048054(struct Player *p)
{
    if ((p->y >> 8) >= gUnk_030012E4)
        return 1;
    return 0;
}
