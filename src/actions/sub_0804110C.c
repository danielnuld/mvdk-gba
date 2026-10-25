#include "player.h"

extern s16 gUnk_03001724;
void sub_08071D28(s32 id, s32 pan, s32 c);

/* sets the pan of sound `id` from object `slot`'s screen x (0..0xF0 -> 4..0x7C) */
void sub_0804110C(s32 slot, s32 id)
{
    struct Player *o = &gPlayer[slot];
    s32 pan = (o->x >> 8) - gUnk_03001724;

    if (pan < 0)
        pan = 0;
    if (pan > 0xF0)
        pan = 0xF0;
    pan = (pan + 8) >> 1;
    if (id != -1)
        sub_08071D28(id, pan, 0);
}
