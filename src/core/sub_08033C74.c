#include "global.h"

extern u32 gUnk_03001718;

void sub_08033C74(void)
{
    *(volatile u16 *)0x04000208 = 0;
    gUnk_03001718 = *(volatile u16 *)0x0400010C << 16 | *(volatile u16 *)0x04000108;
    *(volatile u16 *)0x04000208 = 1;
}
