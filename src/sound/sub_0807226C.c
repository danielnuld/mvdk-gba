#include "snd.h"

extern u8 *gUnk_03001F18;
extern u32 gUnk_03001F14;
extern u32 gUnk_03001F1C;

u8 *sub_0807226C(u32 n)
{
    u8 *p = gUnk_03001F18 + gUnk_03001F1C;
    u32 end = gUnk_03001F1C + n;

    if (end > gUnk_03001F14)
        return 0;
    gUnk_03001F1C = end;
    return p;
}
