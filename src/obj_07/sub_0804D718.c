#include "player.h"

struct Unk03000368 {
    s32 x00;
    s32 x04;
};

struct ActionList {
    u8 x00;
    u8 x01;
};

extern struct Unk03000368 gUnk_03000368;
extern u8 gUnk_03000386;
extern u8 gUnk_080B5F80[];

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_0804D718(struct Player *p)
{
    if (p->x4C > -1 && p->x32 > 0xE1 && gPlayer[p->x4C].x00 == 0x96) {
        s32 cx = p->x + (((struct ActionList *)p->x84)->x01 << 7);
        s32 tx = gUnk_03000368.x00 + 0x800;
        s32 d;

        p->x5C &= 0xFFFFFF00;
        p->x4C = -1;
        if (cx > tx) {
            d = cx - tx;
            if (d >= 0 ? d > 0x7FF : tx - cx > 0x7FF)
                sub_0804A644(p, 0x20, 0, gUnk_03000386, gUnk_080B5F80);
            else
                sub_0804A644(p, 0x21, 0, gUnk_03000386, gUnk_080B5F80);
        } else {
            d = cx - tx;
            if (d >= 0 ? d > 0x7FF : tx - cx > 0x7FF)
                sub_0804A644(p, 0x20, 1, gUnk_03000386, gUnk_080B5F80);
            else
                sub_0804A644(p, 0x21, 1, gUnk_03000386, gUnk_080B5F80);
        }
    } else if (((p->x5C & 0xF0) >> 4) & 4) {
        p->x5C &= 0xFFFFFF00;
        p->x4C = -1;
        sub_0804A644(p, 0x22, p->x40, gUnk_03000386, gUnk_080B5F80);
    }
}
