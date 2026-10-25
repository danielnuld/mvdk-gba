#include "player.h"

extern struct {
    u8 pad_00[0x10];
    u32 x10;
    u8 x14;
    u8 x15;
    u8 pad_16[0x14];
    u8 x2A;
} gUnk_03001A70;

void sub_08041F70(void);

void sub_080424D8(u32 a)
{
    gUnk_03001A70.x10 = a;
    gUnk_03001A70.x14 = 0;
    gUnk_03001A70.x15 = 1;
    sub_08041F70();
    gUnk_03001A70.x2A = 0;
}
