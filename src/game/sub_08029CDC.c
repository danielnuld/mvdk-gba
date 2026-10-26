#include "gba.h"

extern u8 gUnk_03000110;
extern u8 gUnk_03000111;
extern u8 gUnk_03000C28;
extern u16 gUnk_03000112;
extern u16 gUnk_03000114;
extern u16 gUnk_03000116;

void sub_08029CDC(u16 a, u16 b, u16 c)
{
    *(volatile u16 *)0x04000048 = 0x1010;
    *(volatile u16 *)0x0400004A = 0x103F;
    gUnk_03000110 = 0x1F;
    gUnk_03000C28 = 1;
    gUnk_03000111 = 5;
    gUnk_03000112 = a;
    gUnk_03000114 = b;
    gUnk_03000116 = c;
    REG_BLDCNT = 0xFF;
    REG_BLDALPHA = 0;
    REG_BLDY = 0x1F;
}
