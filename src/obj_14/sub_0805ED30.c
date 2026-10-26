#include "player.h"

extern u8 gUnk_030005E9;
extern u8 gUnk_08662CA4[];
extern u16 gUnk_03001C40;
extern u16 gUnk_03001C48;
extern u32 gUnk_03001A1C;
extern u32 gUnk_03001938;

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_08071E14(u32);

void sub_0805ED30(struct Player *o)
{

    if (o->x04 == 0x14) {
        if (o->x0C & 1) {
            sub_0804A644(o, 0x15, o->x40, gUnk_030005E9, gUnk_08662CA4);
            o->y += -0x2000;
        }
    } else {
        if (o->x54 == 0x19)
            sub_08071990(0x5E, 8, 0x10, 0x40, 0, 0x80, 0);
        if (o->x54 == 0x1E) {
            gUnk_03001C40 += 0xFE;
            gUnk_03001C48 -= 0x10;
        }
        if ((u16)(o->x54 - 0x22) <= 0x14)
            gUnk_03001C40 += 6;
        if (o->x54 > 0x36 && !(gUnk_03001A1C & 0x4300)) {
            gUnk_03001938 |= 0x20000;
            sub_08071E14(0x12);
        }
    }
}
