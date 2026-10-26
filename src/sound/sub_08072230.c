#include "snd.h"

extern u8 *gUnk_03001F18;
extern u32 gUnk_03001F14;
extern u32 gUnk_03001F1C;

void sub_08072230(u8 *buf, u32 size)
{
    u32 i;

    gUnk_03001F18 = buf;
    gUnk_03001F14 = size;
    gUnk_03001F1C = 0;
    for (i = 0; i < gUnk_03001F14; i++)
        gUnk_03001F18[i] = 0;
}
