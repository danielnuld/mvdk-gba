#include "player.h"

extern struct { u8 pad[0x20]; u32 x20; } gUnk_03000B90;
extern u32 gUnk_03001A1C;

u8 sub_08048CDC(struct Player *p, void *a)
{
    if (gUnk_03000B90.x20 & 1)
        return 0;
    if (gUnk_03001A1C & 0x100)
        return 1;
    return 0;
}
