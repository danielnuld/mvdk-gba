#include "global.h"

extern volatile u16 gUnk_03001700;

void sub_08033EE0(void)
{
    gUnk_03001700 = 0;
    while (gUnk_03001700 < 2)
        ;
}
