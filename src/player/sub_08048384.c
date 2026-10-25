#include "player.h"

struct Action {
    u8 pad00[0xC];
    s16 x0C;
};

extern u16 gUnk_03001A3C;
extern u8 gUnk_03001990;
extern u8 gUnk_0300196C;

s32 sub_08006B34(s32 x, s32 y, s32 w, s32 h, s32 *dx, s32 *dy, u8 a);

u8 sub_08048384(struct Player *p, struct Action *a)
{
    s16 *box;
    s32 dx, dy;

    if (a->x0C <= gUnk_03001A3C && (gUnk_03001990 & 1)) {
        box = (s16 *)p->x64;
        if (sub_08006B34(p->x + box[2], p->y + box[1] - 0x100, box[3] - box[2], 0x100, &dx, &dy, gUnk_0300196C)) {
            p->x += dx;
            return 1;
        }
    }
    return 0;
}
