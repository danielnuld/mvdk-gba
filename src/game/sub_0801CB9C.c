#include "global.h"

extern u8 gUnk_080797B0[];
extern u8 gUnk_030000C0;

void sub_0801C758(u8, u8);

void sub_0801CB9C(void)
{
    s16 i;

    for (i = 0; i < 8; i++)
        sub_0801C758(gUnk_080797B0[i], i);
    if (gUnk_030000C0 != 0)
        gUnk_030000C0 -= 5;
}
