#include "player.h"

extern u32 gUnk_03001A1C;
extern s32 gUnk_030009C0;

u8 sub_08048E0C(void)
{
    u32 k = gUnk_03001A1C;

    if ((k & 0x2000) && (gUnk_030009C0 == 5 || gUnk_030009C0 == 2 || (k & 0x80000)))
        return 1;
    return 0;
}
