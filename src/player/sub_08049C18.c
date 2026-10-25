#include "player.h"

extern u8 gUnk_03001990;

u8 sub_08049C18(void)
{
    if (gUnk_03001990 & 1)
        return 1;
    return 0;
}
