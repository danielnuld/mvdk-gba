#include "snd.h"

s32 sub_08072144(void)
{
    s32 r = 0;

    if (*(s16 *)((u8 *)gUnk_03001F10 + 0x14BA) == -2)
        r = 1;
    return r;
}
