#include "player.h"

extern s32 gUnk_030019D0[2];
extern s16 gUnk_030012A0;
extern s16 gUnk_03001710;
extern s32 gUnk_030008C8[2];

void sub_0800EF1C(void);

void sub_08040F54(void)
{
    gUnk_030019D0[0] = gUnk_030012A0;
    gUnk_030019D0[1] = gUnk_03001710;
    gUnk_030008C8[0] = ((gUnk_030012A0 >> 1) + 0x78) >> 3;
    gUnk_030008C8[1] = ((gUnk_03001710 >> 1) + 0x50) >> 3;
    sub_0800EF1C();
}
