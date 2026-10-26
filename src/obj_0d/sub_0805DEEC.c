#include "player.h"

extern u32 gUnk_03001A1C;
extern u8 gUnk_030004E9;
extern u8 gUnk_086622A8[];

u8 sub_0805C718(void);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_0805DEEC(struct Player *o)
{
    if ((!sub_0805C718() || !(gUnk_03001A1C & 0x20000000)) && (o->x0C & 1)) {
        sub_0804A644(o, 4, o->x40, gUnk_030004E9, gUnk_086622A8);
        o->x4C = -1;
        o->x5C &= 0xFFFFFF00;
    }
}
