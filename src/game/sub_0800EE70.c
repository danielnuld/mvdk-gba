#include "global.h"

extern u8 gUnk_03000A10[];
extern u8 gUnk_03000BBC;

void sub_0806D7EC(void);

void sub_0800EE70(void)
{
    s8 a = gUnk_03000BBC;

    if (gUnk_03000A10[0x30] == 1) {
        sub_0806D7EC();
        gUnk_03000A10[0xD] = (0x199A * a) >> 16;
        gUnk_03000A10[0xC] = a - gUnk_03000A10[0xD] * 10;
        if (gUnk_03000A10[0xC] > 9)
            gUnk_03000A10[0xC] = 9;
        gUnk_03000A10[0xD] = (0x199A * a) >> 16;
    }
}
