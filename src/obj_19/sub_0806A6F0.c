#include "obj19ctx.h"

static inline struct Obj19Script *Row(void)
{
    u32 b = (u32)gUnk_086651C4;
    s32 d = 7 - gUnk_030006E4->x00->x34;

    return (struct Obj19Script *)((gUnk_030006E4->x1B6 * 7 + d) * sizeof(struct Obj19Script) + b);
}

void sub_0806A6F0(struct Player *o)
{
    u8 r;
    u16 c;

    r = sub_0806AD94(o);
    if (r == 0) {
        if (gUnk_030006E4->x08->x04 == 7 && gUnk_030006E4->x0C->x04 == 7) {
            c = gUnk_030006E4->x1B4;
            gUnk_030006E4->x1B4 = c + 1;
            if ((u16)(c + 1) > Row()->x00[gUnk_030006E4->x1B3].x02) {
                gUnk_030006E4->x1B4 = r;
                sub_08071990(0xB0, 8, 0x10, 0x40, 0, 0x80, 0);
                sub_0804A748(&gUnk_030006E4->x18, o, 4, o->x40, gUnk_030006E4->x10, gUnk_086691BC);
            }
        }
    }
}
