#include "global.h"

extern s32 gUnk_030002B0[];
extern s32 gUnk_030002B8[];
extern s32 gUnk_030002C0[];

void sub_0803430C(void)
{
    gUnk_030002B0[0] = gUnk_030002B8[0] = gUnk_030002C0[0];
    gUnk_030002B0[1] = gUnk_030002B8[1] = gUnk_030002C0[1];
}
