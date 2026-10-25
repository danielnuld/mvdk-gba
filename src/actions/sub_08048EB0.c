#include "player.h"

extern u8 gUnk_03001A38;

u8 sub_08048EB0(struct Player *p, void *a)
{
    if (gUnk_03001A38 != 0)
        return 1;
    return 0;
}
