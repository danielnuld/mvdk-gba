#include "global.h"

u32 sub_08033D58(void)
{
    volatile u16 z = 0;
    volatile u32 *d = (volatile u32 *)0x040000D4;
    d[0] = (u32)&z;
    d[1] = 0x5000000;
    d[2] = 0x81000200;
    return d[2];
}
