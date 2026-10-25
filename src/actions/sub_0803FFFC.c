#include "player.h"

extern struct Player *gUnk_030019AC;
extern u32 gUnk_030019A0;

u8 sub_0803F9A8(struct Player *, u32, u32);

void sub_0803FFFC(struct Player *p)
{
    if (p->x4C != 0)
        return;
    if (gUnk_030019AC->y <= p->y - 0x1D00)
        return;
    if (gUnk_030019AC->y > p->y - 0x1000)
        return;
    if (p->x40 == 0 && gUnk_030019AC->x < p->x) {
        if (gUnk_030019AC->x5C & 0x20) {
            gUnk_030019A0 |= 0x400000;
            p->x4C = -1;
            if (!sub_0803F9A8(gUnk_030019AC, -0x100, 0))
                gUnk_030019AC->x += 0x100;
        } else if (!sub_0803F9A8(gUnk_030019AC, -0x100, 0)) {
            gUnk_030019A0 |= 0x400000;
            p->x4C = -1;
        }
    } else if (p->x40 == 1 && gUnk_030019AC->x > p->x) {
        if (gUnk_030019AC->x5C & 0x80) {
            gUnk_030019A0 |= 0x800000;
            p->x4C = -1;
            if (!sub_0803F9A8(gUnk_030019AC, 0x100, 0))
                gUnk_030019AC->x += -0x100;
        } else if (!sub_0803F9A8(gUnk_030019AC, 0x100, 0)) {
            gUnk_030019A0 |= 0x800000;
            gUnk_030019AC->x += -0x100;
            p->x4C = -1;
        }
    }
}
