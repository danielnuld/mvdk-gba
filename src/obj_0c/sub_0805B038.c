#include "player.h"

struct Room {
    u8 n;
    u8 (*cells)[4];
};

extern struct Room gUnk_08660E4C[];

u8 sub_0805AF24(struct Player *o, u8 v);

u8 sub_0805B038(struct Player *o)
{
    u8 tx = (o->x >> 11) + 1;
    u8 ty = (o->y >> 11) + 1;
    u8 i;

    for (i = 0; i < 8; i++) {
        u8 *c = gUnk_08660E4C[i].cells[0];

        if (c[0] == tx && c[1] == ty) {
            if (sub_0805AF24(o, c[2])) {
                o->x0A = i;
                o->x3E = 1;
                return 1;
            }
            return 0;
        }
    }
    return 0;
}
