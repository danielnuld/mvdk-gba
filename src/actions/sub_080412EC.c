#include "player.h"

/* the first object in use of the given type, or NULL */
struct Player *sub_080412EC(s16 type)
{
    struct Player *o = gPlayer;
    s16 i;

    for (i = 0; i < 20; i++, o++) {
        if (o->x98 && o->x00 == type)
            return o;
    }
    return 0;
}
