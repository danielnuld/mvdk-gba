#include "player.h"

struct AnimEntry;

void sub_0804A644(struct Player *p, s16 anim, u8 flip, u8 palette, const struct AnimEntry *table);

extern u8 gUnk_03000386;
extern u8 gUnk_03000387;
extern u8 gUnk_0300038B;
extern u8 gUnk_0300038C;
extern s32 gUnk_03000390;
extern u8 gUnk_03001BA0;
extern s32 gUnk_03001B88;
extern s32 gUnk_03001BA4;
extern const struct AnimEntry gUnk_080B5F80[];

void sub_0804DD8C(struct Player *p)
{
    u32 mode;

    if ((p->x >> 8) - gUnk_03001BA4 - 0x10 < 0) {
        p->x40 = 0;
        p->oam.hFlip = 0;
    } else {
        p->x40 = 1;
        p->oam.hFlip = 1;
    }
    if (p->x32 > 0) {
        mode = gUnk_03000387;
        if (mode != 1) {
            sub_0804A644(p, 0xB, p->x40 ^ 1, gUnk_03000386, gUnk_080B5F80);
        } else if ((s32)p->x50 > -0xB7C) {
            sub_0804A644(p, 0x28, p->x40, gUnk_03000386, gUnk_080B5F80);
            p->y += 0xA00;
            gUnk_03001BA0++;
            gUnk_03000390 = (gUnk_03001B88 - 0x10) << 8;
            gUnk_0300038C = 0;
            gUnk_0300038B = mode;
        }
    }
}
