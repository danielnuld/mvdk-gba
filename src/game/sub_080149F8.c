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

extern s8 gUnk_03000BB4;

void sub_080149F8(u8 v)
{
    struct Slot *s = &gUnk_08078900[*gUnk_080788F4];
    if (gUnk_03000BB4 == 0) {
        s->x00 = v;
    }
}
