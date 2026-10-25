#include "player.h"

struct Box {
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
};

u8 sub_08006710(struct Box *);

s8 sub_08041350(struct Player *p)
{
    struct Box box;

    box.left = p->boxLeft + 0x100;
    box.right = p->boxRight - 0x100;
    box.top = p->boxTop;
    box.bottom = p->boxBottom;
    return sub_08006710(&box);
}
