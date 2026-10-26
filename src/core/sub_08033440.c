#include "global.h"

extern u16 gUnk_030012A0;
extern u16 gUnk_03001720;
extern u16 gUnk_03001710;
extern u16 gUnk_0300170C;
extern u16 gUnk_03001724;
extern u16 gUnk_030012F4;

void sub_08033440(void)
{
    if (*(s16 *)&gUnk_030012A0 < 0)
        gUnk_030012A0 = 0;
    if (((s16)gUnk_030012A0 >> 1) + 0xF0 >= *(s16 *)&gUnk_03001720)
        gUnk_030012A0 = (gUnk_03001720 - 0xF0) * 2;
    if (*(s16 *)&gUnk_03001710 < 0)
        gUnk_03001710 = 0;
    if (((s16)gUnk_03001710 >> 1) + 0xA0 >= *(s16 *)&gUnk_0300170C)
        gUnk_03001710 = (gUnk_0300170C - 0xA0) * 2;
    gUnk_03001724 = (s16)gUnk_030012A0 >> 1;
    gUnk_030012F4 = (s16)gUnk_03001710 >> 1;
}
