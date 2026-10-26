#include "player.h"

extern u32 gUnk_03001A1C;
extern u8 gUnk_030006B9;
extern u8 gUnk_08663C88[];

u8 sub_08062D8C(struct Player *o);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_080639CC(struct Player *o)
{
    if ((sub_08062D8C(o) == 0 || !(gUnk_03001A1C & 0x20000000)) && (o->x0C & 1)) {
        sub_0804A644(o, 4, o->x40, gUnk_030006B9, gUnk_08663C88);
        o->x4C = -1;
        o->x5C &= ~0xFF;
    }
}
