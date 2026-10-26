#include "snd.h"

void sub_0807229C(void);

void sub_08071EE4(void)
{
    REG_DMA1CNT = 0;
    REG_DMA2CNT = 0;
    *(volatile u16 *)0x04000084 = 0;
    *(volatile u32 *)0x04000104 = 0;
    sub_0807229C();
    gUnk_03001F10 = 0;
}
