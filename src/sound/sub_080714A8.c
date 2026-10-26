#include "global.h"

extern struct { u8 pad[0x8C]; u32 x8C; } gUnk_03001E50;

void sub_080714A8(void)
{
    gUnk_03001E50.x8C = 0;
}
