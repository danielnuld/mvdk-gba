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
    u8 pad14[0x313 - 0x14];
    u8 x313;
    u8 pad314[0x36B - 0x314];
    u8 x36B;
    u8 pad36C[0x37C - 0x36C];
};
extern struct Slot *gUnk_08078900;
extern u8 *gUnk_080788F4;

extern u8 gUnk_080A8668[];

u8 sub_08014C6C(void)
{
    struct Slot *s = &gUnk_08078900[*gUnk_080788F4];
    u8 i;
    if (s->x313 & 0x80) {
        i = 0;
        if (s->x08 >= gUnk_080A8668[0]) {
            do {
                i++;
                if (i > 0xB) break;
            } while (s->x08 >= gUnk_080A8668[i]);
        }
        return i + 1;
    }
    return 0;
}
