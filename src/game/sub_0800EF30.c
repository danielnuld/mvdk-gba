#include "global.h"

extern u8 gUnk_03000A10[];

void sub_0801B310(void);
s32 sub_08033658(void);
void sub_08071E14(s32);
void sub_08071990(s32, s32, s32, s32, s32, s32, s32);

s32 sub_0800EF30(void)
{
    s32 r;

    gUnk_03000A10[0x39] = 0;
    sub_0801B310();
    r = sub_08033658();
    if (r != 0) {
        gUnk_03000A10[0x34] = 0;
        sub_08071E14(0x40);
        return 3;
    }
    if (gUnk_03000A10[0xB6] == 1) {
        gUnk_03000A10[0xB6] = r;
        sub_08071990(0x41, 8, 1, 0x40, r, 0x80, r);
    }
    return 2;
}
