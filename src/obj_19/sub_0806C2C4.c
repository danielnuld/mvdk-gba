#include "player.h"

extern s16 **gUnk_030006E4;

u16 sub_0806B3A4(void);
u16 sub_0806B4FC(void);

u32 sub_0806C2C4(void)
{
    s32 v = (*gUnk_030006E4)[2];

    if (v < 3)
        return sub_0806B3A4();
    if (v > 5)
        return sub_0806B4FC();
    return 0;
}
