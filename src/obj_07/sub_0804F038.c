#include "player.h"

extern u8 gUnk_03001BC8;
extern struct Player *gUnk_03001BB0[];

u8 sub_0804F038(s32 x, s32 y, u16 w, u16 h)
{
    s16 i;

    for (i = 0; i < gUnk_03001BC8; i++) {
        struct Player *o = gUnk_03001BB0[i];
        s32 cx = (o->x >> 8) + (((u8 *)o->x84)[1] >> 1);
        s32 oy = o->y >> 8;

        if (oy > y && oy - y < (s16)h) {
            s32 ww = (s16)w;
            if (cx - x >= 0 ? cx - x < ww : x - cx < ww)
                return 1;
        }
    }
    return 0;
}
