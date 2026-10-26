/* NONMATCHING: only the order of the two parameter copies at entry differs (ROM copies r1 to r6 before r0 to r5) */
#include "global.h"

extern u8 gUnk_03001994;
extern u16 gUnk_03000800[];
extern u8 gUnk_03000806[];
extern u16 gUnk_0300080C[];
extern u16 gUnk_03000814[];
extern u8 gUnk_0300081A[];
extern u8 gUnk_03001E40[];

void sub_08070344(s32 a, s32 b, u8 c)
{
    gUnk_03000800[gUnk_03001994 - 1] = 0;
    gUnk_03000806[gUnk_03001994 - 1] = 1;
    if (c)
        gUnk_0300081A[gUnk_03001994 - 1] = 1;
    else
        gUnk_0300081A[gUnk_03001994 - 1] = 0;
    gUnk_0300080C[gUnk_03001994 - 1] = a << 3;
    gUnk_03000814[gUnk_03001994 - 1] = b << 3;
    gUnk_03001E40[gUnk_03001994 - 1] = 0;
}
