#include "player.h"

struct Action {
    u8 pad_00[0x6];
    u8 x06;   /* x5C mode bits to test */
    u8 pad_07;
    s16 x08;  /* object type */
};

extern u8 gUnk_03001950;
extern u8 gUnk_0300198C;

/* animations 0x1D..0x22 and 0, 1 */
#define BUSY(o) ((u16)((u16)(o)->x04 - 0x1D) <= 5 || (u16)(o)->x04 <= 1)
/* animations 0x31..0x38 */
#define BUSY2(o) ((u16)((u16)(o)->x04 - 0x31) <= 7)

/* the linked object (x4C) is of type a->x08 and p's x5C mode (& 0xF) has one of the bits a->x06; types 0xB2/0xB4/0xB6
 * must not be in the animations above; type 4: only for the object gUnk_03001950, starts the gUnk_0300198C timer
 * (13) when it is 0, else unlinks */
u8 sub_080444B0(struct Player *p, struct Action *a)
{
    struct Player *o;
    u16 t, me;

    if (p->x4C != -1 && ((p->x5C & 0xF) & a->x06)) {
        o = &gPlayer[p->x4C];
        if (o->x00 == a->x08) {
            t = o->x00;
            if (t != 4) {
                if (t == 0xB2 && BUSY(o))
                    return 0;
                me = p->x00;
                if (me == 0xB2 && BUSY(p))
                    return 0;
                if (t == 0xB4 && BUSY(o))
                    return 0;
                if (me == 0xB4 && BUSY(p))
                    return 0;
                if (t == 0xB6 && BUSY(o))
                    return 0;
                if (me == 0xB6 && BUSY(p))
                    return 0;
                if (t == 0xB2 && BUSY2(o))
                    return 0;
                if (t == 0xB4 && BUSY2(o))
                    return 0;
                if (t == 0xB6 && BUSY2(o))
                    return 0;
                return 1;
            }
            if (p->x3D == gUnk_03001950) {
                if (!gUnk_0300198C) {
                    gUnk_0300198C = 0xD;
                    return 1;
                }
            } else {
                p->x4C = -1;
            }
        }
    }
    return 0;
}
