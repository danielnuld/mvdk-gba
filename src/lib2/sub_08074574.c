#include "global.h"

extern u16 (*gUnk_03001F34)(u8, u8 *, u8);

u32 sub_08074574(u8 *src, u8 *dest)
{
    *(volatile u8 *)0x0E005555 = 0xAA;
    *(volatile u8 *)0x0E002AAA = 0x55;
    *(volatile u8 *)0x0E005555 = 0xA0;
    *dest = *src;
    return gUnk_03001F34(1, dest, *src);
}
