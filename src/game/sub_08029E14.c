#include "gba.h"

extern u8 gUnk_03000110;
extern u8 gUnk_03000111;
extern u8 gUnk_03000C28;

void sub_08029E14(void)
{
    gUnk_03000110 = 0x1F;
    gUnk_03000C28 = 1;
    gUnk_03000111 = 5;
    REG_BLDCNT = 0xFF;
    REG_BLDALPHA = 0;
    REG_BLDY = 0x1F;
}
