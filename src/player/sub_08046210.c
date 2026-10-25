#include "player.h"

struct Action {
    u8 pad_00[0x4];
    s16 x04;  /* direction */
    u8 pad_06[0x6];
    u8 x0C;
};

struct Box {
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
};

extern u8 gUnk_03001B64;
extern u8 gUnk_03001B68;
extern u8 gUnk_03001B74;
extern u8 gUnk_03001B5C;
extern struct Player *gUnk_030019AC;

u32 sub_08002580(s32 x, s32 y, s32 w, s32 h, s32 *a, s32 *b, s32 *c, u8 kind);
u32 sub_080066FC(struct Box *, s32, s32, s32);
void sub_0803E128(s16 index, u16 frameNum);

u8 sub_08046210(struct Player *p, struct Action *a)
{
    s32 o0, o1, o2;
    struct Box box;
    s16 *hb = (s16 *)p->x64;
    struct Player *o;

    if (!sub_08002580(p->x + hb[2] + (a->x04 << 8), p->y + p->x32 + hb[1] - 0x800, hb[3] - hb[2], 0x100,
                      &o0, &o1, &o2, a->x0C))
        return 0;
    if (p->x04 != 0x1A0 && o0 != 0)
        return 0;
    box.left = p->boxLeft;
    box.right = p->boxRight;
    box.top = p->boxTop;
    box.bottom = p->boxBottom;
    if (!(sub_080066FC(&box, a->x04 << 8, 0, 0) & 0x7F)) {
        if (p->x04 == 0x1A0) {
            o = &gPlayer[gPlayer[gUnk_03001B64].x48];
            if (o->x04 == 0xD)
                sub_0803E128(o->x3D, 0xC);
            else
                sub_0803E128(o->x3D, 0x10);
            gUnk_03001B68 = 0;
            gUnk_03001B64 = 0;
            gUnk_03001B74 = 0;
            gUnk_03001B5C = 0;
            return 1;
        }
        o = &gPlayer[gPlayer[gUnk_03001B64].x48];
        if (o->x40 == gUnk_030019AC->x40) {
            if (o->x04 == 0xA || o->x04 == 0xC || o->x04 == 0xB || o->x04 == 2 || o->x04 == 3 || o->x04 == 4)
                sub_0803E128(o->x3D, 4);
            else
                sub_0803E128(o->x3D, 7);
        } else {
            if (o->x04 == 0xA || o->x04 == 0xC || o->x04 == 0xB || o->x04 == 2 || o->x04 == 3 || o->x04 == 4)
                sub_0803E128(o->x3D, 0xD);
            else
                sub_0803E128(o->x3D, 0x11);
        }
        if (a->x04 < 0)
            gUnk_03001B5C = gUnk_03001B64;
        else
            gUnk_03001B74 = gUnk_03001B64;
        return 1;
    }
    return 0;
}
