#include "player.h"

/* sets object slot's hitbox {top, bottom, left, right} */
void sub_08041328(s16 slot, s16 top, s16 bottom, s16 left, s16 right)
{
    s16 *h = (s16 *)gPlayer[slot].x64;

    h[1] = bottom;
    h[0] = top;
    h[2] = left;
    h[3] = right;
}
