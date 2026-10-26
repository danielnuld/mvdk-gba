#include "global.h"

extern u8 *gUnk_03000924;
void sub_08001DBC();

u32 sub_08006A34(void)
{
    s32 i;
    for (i = 0; i < 3; i++)
        sub_08001DBC(0, 0, 0, (u8)(*(s32 *)(i * 4 + (u32)gUnk_03000924 + 0x348) - 1));
    return 7;
}
