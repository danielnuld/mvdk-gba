#include "player.h"

extern u16 gUnk_03000508;
extern u16 gUnk_03000516;
extern u16 gUnk_03000514;
extern u8 gUnk_0300050B;
extern u8 gUnk_0300050A;
extern u8 gUnk_030004E9;
extern u8 gUnk_086622A8[];

u8 sub_0805C718(struct Player *o);
void sub_0804A644(struct Player *p, s32 anim, u8 flip, u8 palette, void *table);
void sub_080410B4(s32 slot, s32 sound, s32 c);

void sub_0805C034(struct Player *o)
{
    if (sub_0805C718(o) == 0 && gUnk_03000508 == 0) {
        if (gUnk_03000516 != 0)
            gUnk_03000508 = 0x1E;
        else
            gUnk_03000508 = gUnk_03000514;
        if (gUnk_0300050B != 0) {
            sub_080410B4(o->x3D, 0xF6, 0);
            sub_0804A644(o, 7, 0, gUnk_030004E9, gUnk_086622A8);
        } else if (gUnk_0300050A != 0) {
            sub_0804A644(o, 6, 0, gUnk_030004E9, gUnk_086622A8);
        } else {
            sub_0804A644(o, 8, 1, gUnk_030004E9, gUnk_086622A8);
        }
    }
}
