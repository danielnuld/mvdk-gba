#include "player.h"

u8 sub_080527DC(struct Player *p);
u8 sub_08052A64(struct Player *p);

void sub_080535DC(struct Player *p)
{
    if (!sub_080527DC(p))
        sub_08052A64(p);
}
