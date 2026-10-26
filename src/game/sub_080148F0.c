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

static inline u8 chk(struct Slot *s, u32 id)
{
    if (id <= 2 && (s->x13 & 0x80)) return 1;
    return 0;
}

u32 sub_080148F0(u32 bits)
{
    struct Slot *s = &gUnk_08078900[*gUnk_080788F4];
    if (bits == 1) {
        if (!chk(s, *gUnk_080788F4)) {
            s->x04 &= ~1;
            return 0;
        }
    } else if ((s->x04 & bits) == 0) {
        return 0;
    }
    return 1;
}
