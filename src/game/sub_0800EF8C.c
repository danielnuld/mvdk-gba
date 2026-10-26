#include "global.h"

extern u8 gUnk_03000A10[];

void sub_0801B310(void);
void sub_08071990(s32, s32, s32, s32, s32, s32, s32);

s32 sub_0800EF8C(void)
{
    gUnk_03000A10[0x39] = 0;
    sub_0801B310();
    gUnk_03000A10[0x34]++;
    if (gUnk_03000A10[0x34] > 0xE) {
        sub_08071990(0x23, 8, 1, 0x40, 0, 0x80, 0);
        return 0;
    }
    return 3;
}
