#include "player.h"

extern u8 gUnk_0300042F;
extern u8 gUnk_08660EA8[];
extern u16 gUnk_03001C40;
extern u8 gUnk_03000434;
extern u32 gUnk_03001938;
extern s16 gUnk_03001720;

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_08071E14(u32);

void sub_0805A184(struct Player *o)
{
    if (o->x04 == 0xE) {
        if (o->x54 == 9)
            sub_08071990(0x5F, 8, 0x10, 0x40, 0, 0x80, 0);
        if (o->x0C & 1) {
            sub_0804A644(o, 0xF, o->x40, gUnk_0300042F, gUnk_08660EA8);
            o->y += -0x2000;
        }
    } else if (o->x04 == 0xF) {
        if (o->x0C & 1) {
            sub_08071990(0x94, 8, 0x10, 0x40, 0, 0x80, 0);
            if (o->x > 0x6400)
                sub_0804A644(o, 0x10, 0, gUnk_0300042F, gUnk_08660EA8);
            else
                sub_0804A644(o, 0x10, 1, gUnk_0300042F, gUnk_08660EA8);
        }
    } else if (o->x04 == 0x10) {
        if (o->x0C & 1) {
            gUnk_03001C40 += 0x100;
            sub_0804A644(o, 0x11, o->x40, gUnk_0300042F, gUnk_08660EA8);
        }
    } else if (gUnk_03000434 == 3) {
        if (o->x >> 8 < -0x3F) {
            o->x = -0x4000;
            gUnk_03001938 |= 0x20000;
            sub_08071E14(0x12);
        }
    } else if (o->x >> 8 > gUnk_03001720) {
        o->x = (gUnk_03001720 + 1) << 8;
        gUnk_03001938 |= 0x20000;
        sub_08071E14(0x12);
    }
}
