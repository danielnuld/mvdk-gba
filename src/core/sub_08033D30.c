#include "global.h"

void sub_08033D30(void)
{
    u16 z = 0xFC;
    volatile u16 *s = &z;
    u16 *d = (u16 *)0x6000000;
    s32 i = 0xC000;
    do {
        *d++ = *s;
    } while (--i != 0);
}
