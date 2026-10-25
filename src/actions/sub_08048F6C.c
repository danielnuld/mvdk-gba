#include "player.h"

extern u32 gUnk_03001A1C;

u8 sub_08048F6C(struct Player *p, void *a)
{
    if (gUnk_03001A1C & 0x20000000)
        return 1;
    return 0;
}
