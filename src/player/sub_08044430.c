#include "player.h"

u8 sub_08044430(struct Player *p)
{
    s32 i = p->x4C;
    s32 d;

    if (i > 0) {
        struct Player *o = &gPlayer[i];

        if (o->x5C & 0x2000) {
            if (p->x5C & 0xF) {
                d = p->boxBottom - o->y;
                if (d < 0)
                    d = o->y - p->boxBottom;
                if (d > 0x77 || o->x00 != 0x7E) {
                    if (d <= 0x7FF)
                        p->y += 0x500;
                    return 1;
                }
            } else if (p->x0B == i) {
                d = p->boxBottom - o->y;
                if (d < 0)
                    d = o->y - p->boxBottom;
                if (o->x00 != 0x7E) {
                    if (d <= 0x7FF)
                        p->y += 0x500;
                    return 1;
                }
            }
        }
    }
    return 0;
}
