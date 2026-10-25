#include "player.h"

extern u32 gUnk_03001A1C;
extern struct Player *gUnk_030019AC;
extern s8 gUnk_03000B80;

u8 sub_08048EE8(void)
{
    if ((gUnk_03001A1C & 0x70800)
        && ((((u32 *)gUnk_030019AC->x84)[3] & 0x1000000)
            || (gUnk_03000B80 == 1 && (gUnk_03001A1C & 0x2000000))))
        return 1;
    return 0;
}
