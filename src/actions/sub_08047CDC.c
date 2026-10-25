#include "player.h"

extern struct { u8 pad[0x10]; u32 x10; } gUnk_03001A70;

u8 sub_08047CDC(void)
{
    if (gUnk_03001A70.x10 == 0)
        return 1;
    return 0;
}
