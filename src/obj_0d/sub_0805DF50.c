#include "player.h"

extern struct Player *gUnk_03001C78;

u32 sub_0805DF50(struct Player *o)
{
    if (gUnk_03001C78->x04 <= 0xE)
        return ((u32 (*)(struct Player *))((u32 *)o->xA0)[0xD])(o);
}
