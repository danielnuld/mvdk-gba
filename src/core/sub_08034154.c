#include "global.h"

extern u8 gUnk_03000B80;
s32 sub_0806C2C4();

u16 sub_08034154(void)
{
    if ((s8)gUnk_03000B80 == 5)
        return sub_0806C2C4();
    return 0;
}
