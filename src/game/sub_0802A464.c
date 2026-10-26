#include "global.h"

extern u16 gUnk_0300012A;

void sub_080740C0(u16, u32, u32, u32);

u32 sub_0802A464(void)
{
    u32 i;
    u32 buf = 0x02032000;
    u8 *tail = (u8 *)0x02032FF8;

    if (gUnk_0300012A != 0xFFFF)
        return 0;
    for (i = 0; (s32)i <= 1; i++) {
        sub_080740C0(i, 0, buf, 0x1000);
        if (tail[0] == 0x44 && tail[1] == 0x4B)
            return 0;
    }
    return 1;
}
