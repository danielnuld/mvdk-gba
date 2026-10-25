#include "player.h"

extern s16 gUnk_03001724;
u32 sub_08071990(u32, u8, u32, u8, u32, u32, u32);

/* sound effect panned from object slot's screen x (as sub_08040FC0) */
u32 sub_080410B4(s32 slot, u32 id, u32 vol)
{
    struct Player *o = &gPlayer[slot];
    s32 x = (o->x >> 8) - gUnk_03001724;
    if (x < 0)
        x = 0;
    if (x > 0xF0)
        x = 0xF0;
    x = (x + 8) >> 1;
    return sub_08071990(id, vol, 0x10, x, 0, 0x80, 0);
}
