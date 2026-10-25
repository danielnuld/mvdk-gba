#include "player.h"

struct Unk03000368 {
    s32 x00;
    s32 x04;
};

extern struct Unk03000368 gUnk_03000368;
extern u32 gUnk_03001A1C;
extern u8 gUnk_03000386;
extern u8 gUnk_03000387;
extern u8 gUnk_080B5F80[];

u8 sub_0804F8A8(struct Player *p);
u8 sub_0804C5FC(struct Player *p);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_0804C6EC(struct Player *p)
{
    s32 dy;

    if ((gUnk_03001A1C & 0x800) || gUnk_03000387 == 3) {
        sub_0804A644(p, 0x39, p->x40, gUnk_03000386, gUnk_080B5F80);
        return;
    }
    if (!sub_0804F8A8(p)) {
        sub_0804A644(p, 4, p->x40, gUnk_03000386, gUnk_080B5F80);
        return;
    }
    dy = gUnk_03000368.x04 - p->y;
    if (dy < 0)
        dy = p->y - gUnk_03000368.x04;
    if (sub_0804C5FC(p))
        return;
    if (p->x54 > 0x3C) {
        sub_0804A644(p, 0x32, p->x40, gUnk_03000386, gUnk_080B5F80);
        return;
    }
    if (dy > 0x2000) {
        if (gUnk_03000368.x04 < p->y) {
            if (p->x04 != 0x33)
                sub_0804A644(p, 0x33, p->x40, gUnk_03000386, gUnk_080B5F80);
        } else {
            if (p->x04 != 0x34)
                sub_0804A644(p, 0x34, p->x40, gUnk_03000386, gUnk_080B5F80);
        }
    } else if (p->x04 != 0x34 && gUnk_03000368.x04 - 0xA00 > p->y) {
        sub_0804A644(p, 0x34, p->x40, gUnk_03000386, gUnk_080B5F80);
    }
}
