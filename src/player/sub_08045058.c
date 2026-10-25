#include "player.h"

struct Action {
    u8 pad_00[0xC];
    s16 x0C;
};

extern u16 gUnk_03001A3C;
extern u8 gUnk_03001990;
extern u8 gUnk_03001B68;
extern u8 gUnk_03001B64;
extern u8 gUnk_03001B50;

s32 sub_08002580(s32, s32, s32, s32, s32 *, s32 *, s32 *, u8);

u8 sub_08045058(struct Player *p, struct Action *a)
{
    s32 c, d, x;

    if (a->x0C < gUnk_03001A3C && (gUnk_03001990 & 1)) {
        s16 *hb = (s16 *)p->x64;
        s32 r = sub_08002580(p->x + hb[2], p->y + hb[1] - 0x800, hb[3] - hb[2], 0x100, &c, &d, &x, 0);

        if (r != 0) {
            p->x = x;
            return 1;
        }
        if (gPlayer[p->x4C].x00 == 0x73 || gPlayer[p->x4C].x00 == 0xC5) {
            if (p->boxTop < gPlayer[p->x4C].boxTop + 0xA00)
                return 0;
            if (p->boxBottom > gPlayer[p->x4C].boxBottom + 0x1800) {
                gUnk_03001B68 = 0;
                return 0;
            }
            if (p->x40 == 0)
                p->x = gPlayer[p->x4C].x - 0xB00;
            else
                p->x = gPlayer[p->x4C].x - 0xB00;
            gUnk_03001B68 = 1;
            gUnk_03001B64 = p->x4C;
            p->x4C = -1;
            return 1;
        }
    }
    gUnk_03001B68 = 0;
    gUnk_03001B64 = 0;
    gUnk_03001B50 = 0;
    return 0;
}
