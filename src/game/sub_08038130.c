#include "global.h"

struct Link {
    u32 x00;
    u8 x04, x05;
    u8 pad06[0x2E];
    s32 x34;
    u8 pad38[0xC];
    s32 x44;
    s32 x48;
};
extern struct Link gUnk_030018C0;
extern u8 gUnk_080A86F4[];
extern u8 gUnk_080A86FA[];

u32 sub_08037C50(u8 *, u8 *);
void sub_08037FE8(void);
void sub_08037FF4(void);
void sub_0803805C(u16);

u32 sub_08038130(u16 a)
{
    u32 r;
    gUnk_030018C0.x04 = gUnk_080A86F4[gUnk_030018C0.x34];
    if (a == 0 && gUnk_030018C0.x34 == 1) {
        gUnk_030018C0.x04 = gUnk_080A86F4[0];
    }
    if (gUnk_030018C0.x34 == 3 || gUnk_030018C0.x34 == 5) {
        gUnk_030018C0.x05 = gUnk_030018C0.x48;
    }
    gUnk_030018C0.x00 = r = sub_08037C50(&gUnk_030018C0.x04, &gUnk_030018C0.x04 + 0x10);
    if (r & 0x3000) {
        gUnk_030018C0.x44 = 0x3C;
        gUnk_030018C0.x34 = gUnk_080A86FA[gUnk_030018C0.x34];
    } else if (r != 0) {
        sub_08037FF4();
        if ((gUnk_030018C0.x00 & 0xF) == ((gUnk_030018C0.x00 >> 8) & 0xF)) {
            sub_0803805C(a);
            gUnk_030018C0.x44 = 0;
        } else if (gUnk_030018C0.x44 <= 0x3B) {
            gUnk_030018C0.x44++;
        } else {
            gUnk_030018C0.x34 = gUnk_080A86FA[gUnk_030018C0.x34];
        }
    } else {
        sub_08037FE8();
    }
    return 0;
}
