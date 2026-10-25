#include "player.h"

extern s16 gUnk_03001720;

u8 sub_08048088(struct Player *p)
{
    if ((p->x >> 8) + ((u8 *)p->x84)[1] >= gUnk_03001720)
        return 1;
    return 0;
}
