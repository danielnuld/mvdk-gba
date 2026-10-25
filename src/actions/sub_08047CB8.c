#include "player.h"

s8 sub_08006710(s32 *box);

s8 sub_08047CB8(struct Player *p)
{
    s32 box[4];
    box[0] = p->boxLeft;
    box[2] = p->boxRight;
    box[1] = p->boxTop;
    box[3] = p->boxBottom;
    return sub_08006710(box);
}
