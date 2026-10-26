#include "global.h"

extern struct { u8 pad[0x34]; s32 x34; } gUnk_030018C0;

u8 sub_08038264(void)
{
    if (gUnk_030018C0.x34 == 4) return 1;
    return 0;
}
