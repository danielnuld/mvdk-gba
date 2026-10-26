#include "global.h"

extern s32 gUnk_030002C0[];
extern s16 gUnk_030012A0;
extern s16 gUnk_03001710;

void sub_0803432C(void)
{
    gUnk_030002C0[0] = gUnk_030012A0 << 7;
    gUnk_030002C0[1] = gUnk_03001710 << 7;
}
