#include "player.h"

struct Unk03000368 {
    s32 x00;
    s32 x04;
};

extern struct Unk03000368 gUnk_03000368;
extern u8 gUnk_03001A50;
extern u8 gUnk_03000386;
extern u8 gUnk_080B5F80[];

u8 sub_0804E098(struct Player *p, s32 x, s32 dist);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

u8 sub_0804C5FC(struct Player *p)
{
    s32 dx;
    struct Player *o;

    if (p->x43 <= 0) {
        p->x0B = 0xFF;
        p->x4C = -1;
        sub_0804A644(p, 4, 0, gUnk_03000386, gUnk_080B5F80);
        return 1;
    } else {
        o = &gPlayer[p->x43];
        p->x50 = 0;
        p->x32 = 0;
        p->y = o->y - 0xF00;
        p->oam.y = p->y >> 8;
        if (gUnk_03001A50 == 4 && p->x04 != 0x36) {
            dx = gUnk_03000368.x00 - p->x;
            if (dx < 0)
                dx = p->x - gUnk_03000368.x00;
            if (dx > 0x1400 && !sub_0804E098(p, gUnk_03000368.x00, 0x1000)) {
                if (gUnk_03000368.x00 - p->x < 0) {
                    sub_0804A644(p, 0x36, 0, gUnk_03000386, gUnk_080B5F80);
                    return 1;
                }
                sub_0804A644(p, 0x36, 1, gUnk_03000386, gUnk_080B5F80);
                return 1;
            }
        }
        return 0;
    }
}
