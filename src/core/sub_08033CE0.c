#include "global.h"

u32 sub_08033CE0(void)
{
    volatile u32 z = 0;
    volatile u32 *d = (volatile u32 *)0x040000D4;
    d[0] = (u32)&z;
    d[1] = 0x2000000;
    d[2] = 0x85010000;
    d[2];
    z = 0;
    d[0] = (u32)&z;
    d[1] = 0x3000000;
    d[2] = 0x85001F80;
    return d[2];
}
