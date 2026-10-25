/* NONMATCHING: register allocation only. ROM: id = p->x4C in r2, &gPlayer[id] in r3, the sub_08002580 result in r4;
 * ours: id r4, the address r2, the result r3 (global-alloc priority: the ROM allocates id before the address). */
#include "player.h"
struct Action { u8 pad_00[0xC]; s16 x0C; };
extern u16 gUnk_03001A3C;
extern u8 gUnk_03001B68;
extern u8 gUnk_03001B64;
extern u8 gUnk_03001B50;
s32 sub_08002580(s32 x, s32 y, s32 w, s32 h, s32 *a, s32 *b, s32 *c, u8 layer);
u8 sub_08045270(struct Player *p, struct Action *a)
{
    s32 r0, r1, nx;
    s16 *h;
    s32 r;
    s32 id;

    if (a->x0C < gUnk_03001A3C) {
        h = (s16 *)p->x64;
        r = sub_08002580(p->x + h[2], p->y + h[1] - 0x800, h[3] - h[2], 0x100, &r0, &r1, &nx, 0);
        if (r) {
            p->x = nx;
            return 1;
        }
        id = p->x4C;
        if (gPlayer[id].x00 == 0x73 || gPlayer[id].x00 == 0xC5) {
            if (p->boxTop < gPlayer[id].boxTop + 0xA00)
                return 0;
            if (p->boxBottom > gPlayer[id].boxBottom + 0x1800) {
                gUnk_03001B68 = 0;
                return 0;
            }
            if (p->x40 == 0)
                p->x = gPlayer[id].x - 0xB00;
            else
                p->x = gPlayer[id].x - 0xB00;
            gUnk_03001B68 = 1;
            gUnk_03001B64 = id;
            p->x4C = -1;
            return 1;
        }
    }
    gUnk_03001B68 = 0;
    gUnk_03001B64 = 0;
    gUnk_03001B50 = 0;
    return 0;
}
