/* NONMATCHING: written from the ROM (the file held only this note before). Layout and instructions match; registers differ: the box-pointer giv (&q->boxLeft, also used for q->x84 as [r2, #0x18]) is r3 instead of r2, which shifts the block temps (r1/r2/r3) in all four type cases. Tried: local decl orders, an explicit Box pointer per case or as a second loop pointer. */
#include "player.h"

struct Box {
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
};

struct ActionList {
    u8 pad_00[0xC];
    u32 x0C;
};

struct AnimEntry;

extern s8 gUnk_03001924;
extern s16 gUnk_030003A8;
extern u8 gUnk_030003AD;
extern struct AnimEntry gUnk_080B77F4[];

u32 sub_080066FC(struct Box *, s32, s32, s32);
void sub_0804A644(struct Player *p, s16 a, u8 b, u8 c, struct AnimEntry *e);

u8 sub_08052A64(struct Player *p)
{
    struct Box box;
    s16 *hb;
    u32 r;
    s16 i;

    if (p->x43 > 0)
        return 0;
    hb = (s16 *)p->x64;
    box.left = p->x + hb[2];
    box.right = p->x + hb[3];
    box.top = p->y + hb[0];
    box.bottom = p->y + hb[1];
    r = sub_080066FC(&box, 0, 0x100, 0) & 0x7F;
    if (r == 0) {
        struct Player *q;

        for (q = &gPlayer[1], i = 1; i < 20; q++, i++) {
            if (q->x98 == 0)
                continue;
            if (q->x00 == 0x7C) {
                if (((struct ActionList *)q->x84)->x0C & 0x4000) {
                    s32 l, t, b, rt; l = q->boxLeft; rt = q->boxRight; t = q->boxTop; b = q->boxBottom;

                    if (box.right > l && box.left < rt && box.top + 0x100 < b && box.bottom + 0x100 > t) {
                        p->x4C = q->x3D;
                        gUnk_03001924 = q->x3D;
                        return 0;
                    }
                }
            } else if (q->x00 == 0x7D) {
                if (((struct ActionList *)q->x84)->x0C & 0x400) {
                    s32 l, t, b, rt; l = q->boxLeft; rt = q->boxRight; t = q->boxTop; b = q->boxBottom;

                    if (box.right > l && box.left < rt && box.top + 0x100 < b && box.bottom + 0x100 > t)
                        return 0;
                }
            } else if (q->x00 == 0x7E) {
                if (((struct ActionList *)q->x84)->x0C & 0x400) {
                    s32 l, t, b, rt; l = q->boxLeft; rt = q->boxRight; t = q->boxTop; b = q->boxBottom;

                    if (box.right > l && box.left < rt && box.top + 0x100 < b && box.bottom + 0x100 > t)
                        return 0;
                }
            } else if (q->x00 == 0x7F) {
                if (((struct ActionList *)q->x84)->x0C & 0x400) {
                    s32 l, t, b, rt; l = q->boxLeft; rt = q->boxRight; t = q->boxTop; b = q->boxBottom;

                    if (box.right > l && box.left < rt && box.top + 0x100 < b && box.bottom + 0x100 > t)
                        return 0;
                }
            }
        }
        gUnk_03001924 = -1;
        sub_0804A644(p, 0x10, p->x40, gUnk_030003AD, gUnk_080B77F4);
        return 1;
    }
    if (r == 1) {
        if (gUnk_030003A8 < 0) {
            sub_0804A644(p, 0x10, p->x40, gUnk_030003AD, gUnk_080B77F4);
            p->x0F = r;
            return 1;
        }
        return 0;
    }
    if (r == 0xC)
        p->x36 = 0xC0;
    else if (r == 0xD)
        p->x36 = 0xFF40;
    gUnk_03001924 = -1;
    return 0;
}
