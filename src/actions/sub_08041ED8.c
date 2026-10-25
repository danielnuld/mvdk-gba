#include "player.h"

extern u32 gUnk_03000330;

u32 sub_08034854(u32 size);

void sub_08041ED8(void)
{
    u32 *dst = &gUnk_03000330;

    *dst = sub_08034854(0x1CC);
}
