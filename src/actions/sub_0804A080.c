#include "player.h"

s32 sub_0800456C(struct Player *p, s32 dy, s32 c);

u8 sub_0804A080(struct Player *p, void *a)
{
    if (sub_0800456C(p, -0xA00, 0) == 0)
        return 1;
    return 0;
}
