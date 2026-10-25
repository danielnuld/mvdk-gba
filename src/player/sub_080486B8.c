#include "player.h"

extern u8 gUnk_03001B68;

s8 sub_08044878(struct Player *p);
u32 sub_08002580(s32 x, s32 y, s32 w, s32 h, s32 *a, s32 *b, s32 *c, u8 kind);

s8 sub_080486B8(struct Player *p)
{
    s32 a, b, c;
    u8 kind = gUnk_03001B68;
    s16 *hb;
    u32 r;

    if (kind)
        return sub_08044878(p);
    hb = (s16 *)p->x64;
    r = sub_08002580(p->x + hb[2] - 0xC00, p->y + hb[1] - 0x800, hb[3] - hb[2], 0x100, &a, &b, &c, kind);
    if (r == 0) {
        p->y &= 0xFFFFFF00;
        p->x32 = r;
        return 1;
    }
    return 0;
}
