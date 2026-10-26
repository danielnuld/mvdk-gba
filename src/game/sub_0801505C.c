#include "global.h"

extern u32 gUnk_03000BCC;
extern u32 gUnk_03000BC8;
extern u32 gUnk_03000BC0;
extern u32 gUnk_03000BC4;

void sub_0801505C(void)
{
    u32 v = 0x08015045;
    gUnk_03000BCC = v;
    *(volatile u16 *)0x04000208 = 0;
    *(volatile u16 *)0x04000200 &= 0xFF7F;
    *(volatile u16 *)0x04000134 = 0xC000;
    *(volatile u32 *)0x04000154 = 0;
    *(volatile u16 *)0x04000140 = 0x47;
    *(volatile u16 *)0x04000202 = 0x80;
    *(volatile u16 *)0x04000200 |= 0x80;
    *(volatile u16 *)0x04000208 = 1;
    gUnk_03000BC8 = 0;
    gUnk_03000BC0 = gUnk_03000BC4 = 0;
}
