#include "global.h"

extern s8 gUnk_03000B80;
void sub_08034898(s32 a);
void sub_0802D468(u32, u32, u32, u32);
void sub_080070E8(u32, u32);

void sub_080347DC(void)
{
    u32 buf[4];

    sub_08034898(0);
    if (gUnk_03000B80 == 1)
        sub_0802D468(3, 0x3D, 8, 3);
    else
        sub_0802D468(3, 0x2F, 7, 7);
    sub_080070E8(0x1E, 1);
}
