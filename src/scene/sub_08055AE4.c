#include "global.h"

struct Slot {
    u32 x00, x04;
    u16 x08, x0A, x0C, x0E;
    u8 x10, x11;
    u8 pad[2];
};

extern struct Slot *gUnk_03001C18;
extern u8 gUnk_03001C34;
extern u32 gUnk_03001BE8;

void sub_08055AE4(void)
{
    s32 i;
    for (i = 0; i < 32; i++) {
        gUnk_03001C18[i].x00 = 0;
        gUnk_03001C18[i].x04 = 0;
        gUnk_03001C18[i].x08 = 0;
        gUnk_03001C18[i].x0A = 0;
        gUnk_03001C18[i].x0C = 0;
        gUnk_03001C18[i].x0E = 0;
        gUnk_03001C18[i].x11 = 0;
        gUnk_03001C18[i].x10 = 0;
    }
    gUnk_03001C34 = 0;
    gUnk_03001BE8 = 0;
}
