#include "player.h"

extern u8 gUnk_03000437;

void sub_08039B64(u32 a);

void sub_0805B58C(struct Player *o)
{
    if (o->x0C & 1) {
        sub_08039B64(o->x3D);
        gUnk_03000437--;
    }
}
