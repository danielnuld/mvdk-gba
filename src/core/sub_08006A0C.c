#include "global.h"

extern u8 gUnk_03000934;
extern u8 gUnk_03000B74;
extern u8 *gUnk_0807820C;

void sub_08006A0C(void)
{
    gUnk_03000934 = 1;
    gUnk_03000B74 = *(u16 *)(gUnk_0807820C + 0x400C);
}
