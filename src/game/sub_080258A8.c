#include "global.h"

struct W {
    u8 x00, x01, x02, x03, x04, x05, x06, x07;
    u8 pad[0x0F];
    u8 x17, x18;
    u8 pad2[0x0F];
    u16 x28;
};

extern struct W *gUnk_030000F4;
extern u32 gUnk_03000C10, gUnk_03000C08;
extern u32 gUnk_080798E8[], gUnk_08079938[];

void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

void sub_080258A8(void)
{
    gUnk_030000F4->x18++;
    if (gUnk_030000F4->x28 == 0x2b) {
        gUnk_030000F4->x17 = 4;
        gUnk_03000C10 = gUnk_080798E8[gUnk_030000F4->x17];
        gUnk_03000C08 = gUnk_08079938[gUnk_030000F4->x17];
        gUnk_030000F4->x28 = 0;
        sub_08071990(0xF7, 8, 0x10, 0x40, 0, 0x80, 0);
    }
}
