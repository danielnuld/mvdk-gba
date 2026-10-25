#include "player.h"

extern struct Player *gUnk_03001BD4;

u8 sub_08048BA8(void)
{
    if (gUnk_03001BD4->x04 != 0)
        return 1;
    return 0;
}
