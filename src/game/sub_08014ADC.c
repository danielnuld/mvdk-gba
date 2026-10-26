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

extern u32 gUnk_03000B4C;

void sub_08014ADC(u8 a, u8 b, u16 c)
{
    struct Slot *s = &gUnk_08078900[*gUnk_080788F4];
    u32 t = b >> 1;
    u32 *g = &gUnk_03000B4C;
    u16 *e = (u16 *)((u8 *)s + ((a * 8 + t) << 3) + 0xC);
    *g = *e = *e + c;
}
