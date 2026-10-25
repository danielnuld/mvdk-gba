#include "player.h"

extern s8 gUnk_03000B80;
extern u32 gUnk_030019A0;

u8 sub_08048BF8(void)
{
    if (gUnk_03000B80 == 1 && (gUnk_030019A0 & 0x4000))
        return 1;
    return 0;
}
