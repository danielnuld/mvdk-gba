#include "player.h"

struct Unk28 {
    u8 x00;
    u8 pad_01;
    u16 x02;
    u8 pad_04[0x7];
    u8 x0B;
    u8 pad_0C[0x4];
    s16 x10;
    u8 pad_12[0x4];
    s16 x16;
    s16 x18;
    u8 pad_1A[0x2];
    u32 x1C;
    u32 x20;
    u8 pad_24[0x4];
};

struct Box {
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
};

extern struct Player *gUnk_03001998;
extern s16 gUnk_03001B58;

u32 sub_080066FC(struct Box *, s32, s32, s32);

void sub_0803E1F4(struct Player *p, struct Unk28 *e)
{
    struct Box box;
    s16 *h;

    if (e->x1C & 0x20) {
        p->x = p->x10 + e->x16;
        p->y = p->x14 + e->x18;
    } else if (e->x1C & 0x400000) {
        if (e->x20 & 0x8000) {
            if (e->x10 == 2) {
                struct Player *o = gUnk_03001998;
                p->x = o->x + e->x16;
                p->y = o->y + e->x18;
            }
        } else if (e->x20 & 0x800000) {
            p->x += e->x16;
            p->y += e->x18;
        } else {
            h = *(s16 **)(p->x84 + 0x20);
            if (h == NULL)
                h = (s16 *)p->x64;
            box.left = p->x + h[2] + gUnk_03001B58;
            box.right = p->x + h[3] + gUnk_03001B58;
            box.top = p->y + h[0];
            box.bottom = p->y + h[1];
            if ((sub_080066FC(&box, 0, e->x18, 0) & 0x7F) - 1 > 3)
                p->y = ((p->y & 0xFFFFFF00) + e->x18) & 0xFFFFFF00;
            if ((sub_080066FC(&box, e->x16, 0, 0) & 0x7F) - 1 > 3)
                p->x = p->x + e->x16 + gUnk_03001B58;
        }
    } else {
        p->x = e->x16;
        p->y = e->x18;
    }
    gUnk_03001B58 = 0;
}
