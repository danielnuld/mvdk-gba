#include "global.h"

extern u8 gUnk_08B2CFC8[];
extern u8 gUnk_03000B74;
extern struct {
    u8 pad[0x10];
    u16 x10;
} gUnk_03000B90;

void sub_0800F1E4(s32, u32);

void sub_0800F744(s32 a)
{
    u8 *p = gUnk_08B2CFC8 + a;

    sub_0800F1E4(a, *p);
    gUnk_03000B74 = gUnk_03000B90.x10 = *p;
}
