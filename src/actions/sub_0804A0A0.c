#include "player.h"

s32 sub_0800456C(struct Player *p, s32 flags, s32 c);

u8 sub_0804A0A0(struct Player *p)
{
    if (!sub_0800456C(p, 0xD00, 0))
        return 1;
    return 0;
}
