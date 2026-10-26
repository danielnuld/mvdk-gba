#include "global.h"

struct HS {
    u8 pad[0x60];
    u8 x60;
    u8 x61;
    u8 pad62;
    u8 x63[6];
    u8 x69[6];
};
extern struct HS gUnk_03000A10;
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

void sub_0800A258(void)
{
    if (gUnk_03000A10.x60 != 0) {
        gUnk_03000A10.x60--;
        gUnk_03000A10.x61 |= 1 << gUnk_03000A10.x60;
        gUnk_03000A10.x63[gUnk_03000A10.x60] = 0;
        gUnk_03000A10.x69[gUnk_03000A10.x60] = 0;
        sub_08071990(0x44, 8, 0x10, 0x40, 0, 0x80, 0);
    }
}
