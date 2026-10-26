#include "global.h"

extern s8 gUnk_03000B80;

void sub_0800F1E4(s32, u32);
void sub_0800F2E4(s32, u32);
void sub_0800F3C8(s32, u32);
void sub_0800F484(s32, u32);
void sub_0800F548(s32, u32);
void sub_0800F5C0(s32, u32);

void sub_0800F6EC(s32 a, u32 b)
{
    if (gUnk_03000B80 == 0)
        sub_0800F1E4(a, b);
    else if (gUnk_03000B80 == 1)
        sub_0800F2E4(a, b);
    else if (gUnk_03000B80 == 2)
        sub_0800F3C8(a, b);
    else if (gUnk_03000B80 == 3)
        sub_0800F484(a, b);
    else if (gUnk_03000B80 == 4)
        sub_0800F548(a, b);
    else
        sub_0800F5C0(a, b);
}
