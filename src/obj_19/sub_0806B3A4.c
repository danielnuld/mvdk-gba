#include "obj19ctx.h"

extern struct Player *gUnk_030019AC;
extern u8 gUnk_03001B98;

u32 sub_0806B3A4(void)
{
    u16 r = 0;
    s32 s;

    if (gUnk_03001B98 != 0) {
        s = gUnk_030006E4->x00->x54;
        if (s == 0x1D1) {
            r = 0x10;
        } else if (s == 0x1E0) {
            r = 0x20;
        } else if (s == 0x1EF) {
            r = 0x10;
        }
    } else {
        s = gUnk_030006E4->x08->x04;
        if (s <= 5) {
            if (gUnk_030019AC->x <= 0x43FF)
                r = 0x10;
        } else if (s == 6 && gUnk_030019AC->x40 == 1) {
            r = 0x20;
        } else if (gUnk_030006E4->x08->x04 > 6 && gUnk_030006E4->x00->x04 == 1) {
            s = gUnk_030006E4->x00->x54;
            if (s <= 0x1D0) {
                struct Player *p = gUnk_030019AC;
                s32 x = p->x;

                if ((x <= 0x63FF && p->x40 == 0) || (x <= 0xA3FF && p->x40 == 1)) {
                    r |= 0x10;
                } else if (x > 0xA3FF && p->x40 == 1) {
                    r |= 0x20;
                } else if (gUnk_030019AC->x > 0x7000 && gUnk_030019AC->x40 == 0) {
                    r |= 0x20;
                }
            } else if (s == 0x1D1) {
                r |= 0x10;
            } else if (s == 0x1E0) {
                r |= 0x20;
            } else if (s == 0x1EF) {
                r |= 0x10;
            }
        }
    }
    return r;
}
