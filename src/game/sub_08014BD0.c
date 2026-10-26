#include "global.h"

struct Slot {
    s8 x00;
    u8 x01;
    u8 x02;
    u8 x03;
    u32 x04;
    u8 x08;
    u8 pad09[3];
    u16 x0C;
    u8 pad0E[5];
    u8 x13;
    u8 pad14[0x37C - 0x14];
};
extern struct Slot *gUnk_08078900;
extern u8 *gUnk_080788F4;

u32 sub_0800FE2C(u32 a, u32 b, u32 c, u8 *d);

u8 sub_08014BD0(void)
{
    u8 v;
    return sub_0800FE2C(4, 0, 0, &v);
}
