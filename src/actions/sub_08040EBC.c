#include "player.h"

void sub_08040EBC(u8 slot, u16 bits)
{
    if (slot <= 0x13)
        gPlayer[slot].x9A &= ~bits;
}
