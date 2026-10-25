#include "player.h"

struct Room {
    u8 n;
    u8 (*cells)[4];
};

extern struct Room gUnk_08660E4C[];

u8 sub_0805AF24(struct Player *o, u8 v);

u8 sub_0805B09C(struct Player *o)
{
    u8 tx = (o->x >> 11) + 1;
    u8 ty = (o->y >> 11) + 1;
    u8 *c = gUnk_08660E4C[(s8)o->x0A].cells[o->x3E];

    if (c[0] == tx && c[1] == ty && sub_0805AF24(o, c[2])) {
        u8 k = o->x3E;
        s32 d = gUnk_08660E4C[(s8)o->x0A].n - 1;

        if (d < 0)
            d = 0;
        o->x3E = k + 1;
        return 1;
    }
    return 0;
}
