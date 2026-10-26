#include "player.h"

struct Anim {
    u16 frame;
    u16 timer;
    u32 state;
};

struct Frame {
    u8 pad_00;
    u8 delay;
    u8 pad_02[0x22];
};

extern struct Anim gUnk_03001D20[];
extern struct Frame gUnk_0861DE70[];
extern struct Frame gUnk_086211E0[];
extern struct Frame gUnk_086200B8[];
extern u16 gUnk_030005D0[];
extern u8 gUnk_03000548;

void sub_0805DFB0(void)
{
    u8 i;

    for (i = 0; i < 3; i++) {
        switch (gUnk_03001D20[i].state) {
        case 0:
            gUnk_03001D20[i].timer++;
            if (gUnk_03001D20[i].timer == gUnk_0861DE70[gUnk_03001D20[i].frame].delay) {
                gUnk_03001D20[i].timer = 0;
                gUnk_03001D20[i].frame++;
                if (gUnk_03001D20[i].frame == 0x10)
                    gUnk_03001D20[i].frame = 0;
            }
            break;
        case 2:
            if (gUnk_030005D0[i] <= 0x1D) {
                gUnk_030005D0[i]++;
            } else {
                gUnk_03001D20[i].timer++;
                if (gUnk_03001D20[i].timer == gUnk_086211E0[gUnk_03001D20[i].frame].delay) {
                    gUnk_03001D20[i].timer = 0;
                    gUnk_03001D20[i].frame++;
                    if (gUnk_03001D20[i].frame == 8) {
                        gUnk_03001D20[i].frame = 0;
                        gUnk_03001D20[i].state = 0;
                        gUnk_03000548 |= 1 << i;
                    }
                }
            }
            break;
        case 3:
            gUnk_03001D20[i].timer++;
            if (gUnk_03001D20[i].timer == gUnk_086200B8[gUnk_03001D20[i].frame].delay) {
                gUnk_03001D20[i].timer = 0;
                gUnk_03001D20[i].frame++;
                if (gUnk_03001D20[i].frame == 8) {
                    gUnk_03001D20[i].frame = 0;
                    gUnk_03001D20[i].state = 1;
                }
            }
            break;
        }
    }
}
