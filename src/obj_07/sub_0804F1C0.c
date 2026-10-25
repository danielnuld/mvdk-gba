#include "player.h"

extern const u8 gUnk_080B5424[2];

u8 sub_0804F1C0(u32 v)
{
    if (v >> 11 >= gUnk_080B5424[1])
        return 1;
    return 0;
}
