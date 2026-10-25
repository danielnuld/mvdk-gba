#include "player.h"

s32 sub_0804F908(void);

u8 sub_08048E88(struct Player *p, void *a)
{
    if (sub_0804F908() != 0)
        return 1;
    return 0;
}
