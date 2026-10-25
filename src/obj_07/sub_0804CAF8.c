#include "player.h"

struct Unk03000368 {
    s32 x00;
    s32 x04;
    u8 x08;
};

extern struct Unk03000368 gUnk_03000368;
extern u32 gUnk_03001A1C;
extern u8 gUnk_03001A50;
extern u8 gUnk_03000386;
extern u8 gUnk_03000387;
extern u8 gUnk_080B5F80[];

u8 sub_0804E018(struct Player *p);
u8 sub_0804F8A8(struct Player *p);
u8 sub_0804EC54(struct Player *p);
u8 sub_0804C5FC(struct Player *p);
u8 sub_0804E178(struct Player *p, s32 d);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_0804CAF8(struct Player *p)
{
    s32 dx, dy;

    if ((gUnk_03001A1C & 0x800) || gUnk_03000387 == 3) {
        sub_0804A644(p, 0x39, p->x40, gUnk_03000386, gUnk_080B5F80);
        return;
    }
    if (sub_0804E018(p)) {
        sub_0804A644(p, 0xD, p->x40, gUnk_03000386, gUnk_080B5F80);
        p->x43 = -1;
        p->x0B = -1;
        p->x4C = -1;
        return;
    }
    if (!sub_0804F8A8(p)) {
        sub_0804A644(p, 4, p->x40, gUnk_03000386, gUnk_080B5F80);
        return;
    }
    if (gUnk_03000387 == 1 && sub_0804EC54(p))
        return;
    if (gUnk_03001A50 != 4) {
        sub_0804A644(p, 0x32, p->x40, gUnk_03000386, gUnk_080B5F80);
        return;
    }
    if (sub_0804C5FC(p))
        return;
    dx = gUnk_03000368.x00 - p->x;
    if (dx < 0)
        dx = p->x - gUnk_03000368.x00;
    dy = gUnk_03000368.x04 - p->y;
    if (dy < 0)
        dy = p->y - gUnk_03000368.x04;
    if (gUnk_03000368.x08 == 0 || dx <= 0x7FF) {
        sub_0804A644(p, 0x35, p->x40, gUnk_03000386, gUnk_080B5F80);
        return;
    }
    if (sub_0804E178(p, 0x600)) {
        sub_0804A644(p, 0x37, p->x40, gUnk_03000386, gUnk_080B5F80);
        return;
    }
    if (p->x40 == 0) {
        if (gUnk_03000368.x00 - p->x > 0)
            sub_0804A644(p, 0x36, p->x40 ^ 1, gUnk_03000386, gUnk_080B5F80);
    } else {
        if (gUnk_03000368.x00 - p->x < 0)
            sub_0804A644(p, 0x36, p->x40 ^ 1, gUnk_03000386, gUnk_080B5F80);
    }
}
