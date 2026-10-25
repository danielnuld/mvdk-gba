#include "player.h"

struct MoveTable {
    u8 pad_00[0x1A];
    s16 count;
    s16 *x1C;
    s16 *x20;
};

extern u32 gUnk_03001A1C;

void sub_0804A580(struct Player *p)
{
    struct MoveTable *t = (struct MoveTable *)p->xA0;

    p->x28 = p->x;
    p->x2C = p->y;
    if (t->count == 0) {
        p->x32 = 0;
        p->x30 = 0;
    } else {
        if (gUnk_03001A1C & 0x101000) {
            if (p->x00 <= 0x31) {
                if (p->x40 == 0)
                    p->x30 = -t->x1C[p->x08];
                else
                    p->x30 = t->x1C[p->x08];
            } else {
                p->x32 = 0;
                p->x30 = 0;
                goto end;
            }
        } else {
            if (p->x40 == 0)
                p->x30 = -t->x1C[p->x08];
            else
                p->x30 = t->x1C[p->x08];
        }
        p->x32 = -t->x20[p->x08];
        p->x08++;
        if (p->x08 >= t->count) {
            p->x0C |= 2;
            p->x08 = t->count - 1;
        }
    }
end:
    p->x30 += p->x36;
    p->x50 += p->x32;
}
