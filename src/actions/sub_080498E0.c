#include "player.h"

extern u32 gUnk_030019A0;
extern u8 gUnk_0300196C;

u8 sub_080498E0(void)
{
    if ((gUnk_030019A0 & 0x20000) && gUnk_0300196C == 3)
        return 1;
    return 0;
}
