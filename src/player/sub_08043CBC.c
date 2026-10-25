#include "player.h"

struct Action {
    u8 pad_00[0x7];
    u8 x07;
    u8 pad_08[0x14];
    u32 x1C;
};

extern u8 gUnk_030019A4;
extern u8 gUnk_030019FC;
extern u8 gUnk_03001990;
extern u8 gUnk_030019F4;
extern u8 gUnk_0300194C;

u8 sub_08043CBC(struct Player *p, struct Action *a)
{
    gUnk_030019A4 = 0;
    if ((p->x04 == 0x191 || p->x04 == 0x193 || p->x04 == 0x16F) && p->x02 <= p->x03 - 10)
        return 0;
    if ((p->x04 == 0x192 || p->x04 == 0x16D || p->x04 == 0x170) && p->x02 > 9)
        return 0;
    if (gUnk_030019FC > 2 && !(gUnk_03001990 & 0x30))
        return 0;
    if (a->x1C & 2) {
        if (!(gUnk_030019F4 & a->x07))
            return 1;
    } else if (a->x1C & 4) {
        if (gUnk_03001990 & a->x07) {
            if ((gUnk_03001990 & 0x10) && p->x0B < 0) {
                if ((u16)(p->x04 - 0xF4) <= 0x2B) {
                    if ((s16)p->x36 > 0 && p->x40 == 1)
                        gUnk_0300194C = 1;
                    else if ((s16)p->x36 < 0 && p->x40 == 0)
                        gUnk_0300194C = 1;
                } else {
                    if ((s16)p->x36 > 0 && p->x40 == 0)
                        gUnk_0300194C = 1;
                    else if ((s16)p->x36 < 0 && p->x40 == 1)
                        gUnk_0300194C = 1;
                }
            }
            return 1;
        }
    } else {
        if (gUnk_03001990 == a->x07) {
            if ((gUnk_03001990 & 0x10) && p->x0B < 0) {
                if ((u16)(p->x04 - 0xF4) <= 0x2B) {
                    if ((s16)p->x36 > 0 && p->x40 == 1)
                        gUnk_0300194C = 1;
                    else if ((s16)p->x36 < 0 && p->x40 == 0)
                        gUnk_0300194C = 1;
                } else {
                    if ((s16)p->x36 > 0 && p->x40 == 0)
                        gUnk_0300194C = 1;
                    else if ((s16)p->x36 < 0 && p->x40 == 1)
                        gUnk_0300194C = 1;
                }
            }
            return 1;
        }
    }
    return 0;
}
