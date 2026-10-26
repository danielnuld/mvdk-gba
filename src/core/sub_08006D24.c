#include "global.h"

extern u32 gUnk_03000008[];

void sub_08006D24(u32 n)
{
    if (gUnk_03000008[5] == 0) {
        gUnk_03000008[2] = 1 << n;
        gUnk_03000008[3] = n;
        gUnk_03000008[5] = 1;
    }
}
