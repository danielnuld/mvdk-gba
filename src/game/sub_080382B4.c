#include "global.h"

struct Link {
    u32 x00;
    u8 x04, x05;
    u8 pad06[0x2E];
    s32 x34;
    u8 pad38[0x10];
    s32 x48;
};
extern struct Link gUnk_030018C0;
extern u8 gUnk_080A86F4[];

void sub_080382B4(u16 a)
{
    gUnk_030018C0.x04 = gUnk_080A86F4[gUnk_030018C0.x34];
    if (a == 0 && gUnk_030018C0.x34 == 1) {
        gUnk_030018C0.x04 = gUnk_080A86F4[0];
    }
    if (gUnk_030018C0.x34 == 3 || gUnk_030018C0.x34 == 5) {
        gUnk_030018C0.x05 = gUnk_030018C0.x48;
    }
}
