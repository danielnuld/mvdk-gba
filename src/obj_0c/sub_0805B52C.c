#include "player.h"

u32 sub_0805B52C(struct Player *o)
{
    return ((u32 (*)(struct Player *))(*(u32 **)&o->xA0)[0x34 / 4])(o);
}
