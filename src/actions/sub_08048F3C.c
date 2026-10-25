#include "player.h"

extern s8 gUnk_03000B80;
extern u32 gUnk_03001A1C;

u8 sub_08048F3C(void)
{
    if (gUnk_03000B80 == 1 && (gUnk_03001A1C & 0x800))
        return 1;
    return 0;
}
