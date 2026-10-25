#include "player.h"

extern struct Player *gUnk_03001BD0;
extern s32 gUnk_03001BA4;
extern s32 gUnk_03001B88;

void sub_0804EF98(struct Player *p)
{
    gUnk_03001BD0 = p;
    gUnk_03001BA4 = p->x >> 8;
    gUnk_03001B88 = p->y >> 8;
}
