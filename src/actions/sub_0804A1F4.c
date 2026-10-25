#include "player.h"

extern s16 gUnk_03001724;

u8 sub_0804A1F4(struct Player *p)
{
    if ((p->x >> 8) < gUnk_03001724 + 0x73)
        return 1;
    return 0;
}
