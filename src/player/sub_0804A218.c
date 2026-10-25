#include "player.h"

/* does the box (left, top, right, bottom) overlap this object's collision box? */
u8 sub_0804A218(struct Player *p, s32 left, s32 right, s32 top, s32 bottom)
{
    s32 bl = p->boxLeft;
    s32 br = p->boxRight;
    s32 bt = p->boxTop;
    s32 bb = p->boxBottom;

    if (right > bl && left < br && top < bb && bottom > bt)
        return 1;
    return 0;
}
