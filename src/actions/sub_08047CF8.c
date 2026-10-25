#include "player.h"

struct Unk03001A70 {
    u8 pad_00[0x10];
    s32 x10;
};

extern struct Unk03001A70 gUnk_03001A70;

u8 sub_08047CF8(void)
{
    if (gUnk_03001A70.x10 <= 0xE4)
        return 1;
    return 0;
}
