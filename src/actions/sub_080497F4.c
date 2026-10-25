#include "player.h"

extern u8 gUnk_03000938;
extern u8 gUnk_0300196C;

u8 sub_080497F4(void)
{
    if (gUnk_03000938 == 2)
        return 0;
    return gUnk_0300196C == 2;
}
