#include "gba.h"

extern u8 gUnk_03000110;
extern u8 gUnk_03000C28;
extern u16 gUnk_03000112;
extern u16 gUnk_03000114;

void sub_08029E7C(void)
{
    gUnk_03000C28 = 0;
    gUnk_03000110 = 0;
    REG_BLDCNT = gUnk_03000112;
    REG_BLDALPHA = gUnk_03000114;
    REG_BLDY = 0;
}
