#include "player.h"

extern u32 gUnk_03001938;

u8 sub_08048CBC(struct Player *p, void *a)
{
    if (gUnk_03001938 & 0x8000)
        return 1;
    return 0;
}
