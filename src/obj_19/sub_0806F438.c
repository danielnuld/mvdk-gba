#include "player.h"

void sub_0806F438(struct Player *o)
{
    if (o->x04 == 1) {
        o->x40 ^= 1;
    } else if (o->x04 == 2) {
        o->x0A ^= 1;
    } else {
        o->x40 ^= 1;
        o->x0A ^= 1;
    }
}
