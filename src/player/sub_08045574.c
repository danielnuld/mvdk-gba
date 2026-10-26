#include "player.h"

extern u8 gUnk_03001990;
extern u8 gUnk_03001B64;
extern u8 gUnk_03001B68;

u8 sub_080454C4(struct Player *p, struct Player *o);

u8 sub_08045574(struct Player *p)
{
    struct Player *o;
    s8 d;
    u8 i;

    if (p->x04 == 0x1C2) {
        if (!(gUnk_03001990 & 4))
            return 0;
        for (d = -12; d < 0; d++) {
            for (i = 0, o = gPlayer; i <= 0x13; i++, o++) {
                if ((o->x00 == 0x73 || o->x00 == 0xC5) && gUnk_03001B64 != o->x3D) {
                    u8 hit;
                    p->boxLeft += d << 8;
                    hit = sub_080454C4(p, o);
                    p->boxLeft -= d << 8;
                    if (hit) {
                        if (gUnk_03001B64) {
                            gUnk_03001B64 = o->x3D;
                        } else {
                            gUnk_03001B68 = 1;
                            gUnk_03001B64 = o->x3D;
                        }
                        p->x = gPlayer[p->x4C].x - 0x400;
                        return 1;
                    }
                }
            }
        }
    } else if (p->x04 == 0x1C4) {
        if (!(gUnk_03001990 & 8))
            return 0;
        for (d = 12; d > 0; d--) {
            for (i = 0, o = gPlayer; i <= 0x13; i++, o++) {
                if ((o->x00 == 0x73 || o->x00 == 0xC5) && gUnk_03001B64 != o->x3D) {
                    u8 hit;
                    p->boxRight += d << 8;
                    hit = sub_080454C4(p, o);
                    p->boxRight -= d << 8;
                    if (hit) {
                        if (gUnk_03001B64) {
                            gUnk_03001B64 = o->x3D;
                        } else {
                            gUnk_03001B68 = 1;
                            gUnk_03001B64 = o->x3D;
                        }
                        p->x = gPlayer[p->x4C].x - 0x1400;
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
