#include "player.h"

u32 sub_0804F95C(struct Player *p);

u8 sub_08048E9C(struct Player *p)
{
    if (sub_0804F95C(p) != 0)
        return 1;
    return 0;
}
