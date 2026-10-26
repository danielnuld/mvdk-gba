#include "global.h"

extern u8 *gUnk_03001F10;
void sub_08073914(void *, s32);

void sub_08071C24(void)
{
    s32 i;
    s32 off;

    for (i = 0; i < *gUnk_03001F10; i++) {
        off = i * 0x14;
        *(u8 *)(gUnk_03001F10 + off + 0x14DC) = 0;
        sub_08073914(gUnk_03001F10 + 0xFC8, i);
    }
}
