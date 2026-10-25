#include "player.h"

extern u8 gUnk_03001990;
extern u8 gUnk_03001B68;
extern u8 gUnk_03001B64;

u32 sub_08002580(s32 x, s32 y, s32 w, s32 h, s32 *a, s32 *b, s32 *c, u8 kind);

u8 sub_08049CBC(struct Player *p)
{
    s32 a, b, c;

    if (gUnk_03001990 == 1) {
        u8 kind = gUnk_03001B68;
        if (kind) {
            if (p->boxTop > gPlayer[gUnk_03001B64].boxTop)
                return 1;
        } else {
            s16 *hb = (s16 *)p->x64;
            if (sub_08002580(p->x + hb[2], p->y + 0x800, hb[3] - hb[2], 0x100, &a, &b, &c, kind))
                return 1;
        }
    }
    return 0;
}
