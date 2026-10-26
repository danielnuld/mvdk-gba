#include "global.h"

extern s32 gUnk_030002B0[];
extern s16 gUnk_030012A0;
extern s16 gUnk_03001710;

void sub_08034238(void)
{
    gUnk_030002B0[0] = gUnk_030012A0 << 7;
    gUnk_030002B0[1] = gUnk_03001710 << 7;
}
