#include "player.h"

struct ActionList {
    u8 pad_00[2];
    u8 x02;
    u8 pad_03[9];
    u32 x0C;
};

#define LIST(o) ((struct ActionList *)(o)->x84)

extern u8 gUnk_03001A38;
extern struct Player *gUnk_030019AC;

u32 sub_080066FC(s32 *box, s32 dx, s32 dy, s32 c);

u8 sub_08044238(struct Player *p)
{
    s32 box[4];
    u32 r;

    box[0] = p->boxLeft;
    box[2] = p->boxRight;
    box[1] = p->boxTop;
    box[3] = p->boxBottom;
    r = sub_080066FC(box, 0, 0x100, p->x00 == 0x66 ? 1 : 2);
    if (r == 0)
        return 1;
    if (gUnk_03001A38 == 0) {
        u32 t = r & 0x7F;

        if (t == 1)
            p->x0F = 1;
        else if (t == 2)
            p->x0F = 1;
        if (t == 0xC) {
            p->x36 = 0xC0;
            if (gUnk_030019AC->x0B == p->x3D && !(LIST(gUnk_030019AC)->x0C & 2)
                && (gUnk_030019AC->y >> 8) + 0x28 <= (p->y >> 8) + LIST(p)->x02 && !(p->x5C & 0x80))
                gUnk_030019AC->x36 += 0xC0;
        } else if (t == 0xD) {
            p->x36 = -0xC0;
            if (gUnk_030019AC->x0B == p->x3D && !(LIST(gUnk_030019AC)->x0C & 2)
                && (gUnk_030019AC->y >> 8) + 0x28 <= (p->y >> 8) + LIST(p)->x02 && !(p->x5C & 0x20))
                gUnk_030019AC->x36 -= 0xC0;
        }
    }
    return 0;
}
