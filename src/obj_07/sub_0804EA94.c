#include "player.h"

struct AnimEntry;

struct Unk03000368 {
    s32 x;
    s32 y;
};

void sub_0804A644(struct Player *p, s16 anim, u8 flip, u8 palette, const struct AnimEntry *table);

extern u8 **gUnk_03000374;
extern s16 gUnk_03001720;
extern struct Unk03000368 gUnk_03000368;
extern u8 gUnk_03000386;
extern const struct AnimEntry gUnk_080B5F80[];

u8 sub_0804EA94(struct Player *p, u8 flag)
{
    u8 tx = (p->x >> 11) + 1;
    u8 ty = p->y >> 11;
    u8 tile = (*gUnk_03000374)[tx + ty * (gUnk_03001720 >> 3)];

    if (p->x40 == 0) {
        if (gUnk_03000368.y > p->y - 0x1000) {
            tile &= 0xC;
            if (tile == 0)
                return 0;
            if (tile == 4) {
                sub_0804A644(p, 0xA, p->x40, gUnk_03000386, gUnk_080B5F80);
                return 1;
            }
            if (tile == 8) {
                sub_0804A644(p, 0xC, p->x40, gUnk_03000386, gUnk_080B5F80);
                return 1;
            }
            if (!flag)
                return 0;
            sub_0804A644(p, 4, p->x40, gUnk_03000386, gUnk_080B5F80);
            return 1;
        } else {
            tile &= 3;
            if (tile == 0)
                return 0;
            if (tile == 1) {
                sub_0804A644(p, 0xA, p->x40, gUnk_03000386, gUnk_080B5F80);
                return 1;
            }
            if (tile == 2) {
                sub_0804A644(p, 0xC, p->x40, gUnk_03000386, gUnk_080B5F80);
                return 1;
            }
            if (!flag)
                return 0;
            sub_0804A644(p, 4, p->x40, gUnk_03000386, gUnk_080B5F80);
            return 1;
        }
    } else {
        if (gUnk_03000368.y > p->y - 0x1000) {
            tile &= 0xC0;
            if (tile == 0)
                return 0;
            if (tile == 0x40) {
                sub_0804A644(p, 0xA, p->x40, gUnk_03000386, gUnk_080B5F80);
                return 1;
            }
            if (tile == 0x80) {
                sub_0804A644(p, 0xC, p->x40, gUnk_03000386, gUnk_080B5F80);
                return 1;
            }
            if (!flag)
                return 0;
            sub_0804A644(p, 4, p->x40, gUnk_03000386, gUnk_080B5F80);
            return 1;
        } else {
            tile &= 0x30;
            if (tile == 0)
                return 0;
            if (tile == 0x10) {
                sub_0804A644(p, 0xA, p->x40, gUnk_03000386, gUnk_080B5F80);
                return 1;
            }
            if (tile == 0x20) {
                sub_0804A644(p, 0xC, p->x40, gUnk_03000386, gUnk_080B5F80);
                return 1;
            }
            if (!flag)
                return 0;
            sub_0804A644(p, 4, p->x40, gUnk_03000386, gUnk_080B5F80);
            return 1;
        }
    }
}
