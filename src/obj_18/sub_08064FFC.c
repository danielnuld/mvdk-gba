#include "player.h"

struct AnimEntry {
    u8 pad_00[0x30];
    void (*x30)(struct Player *);
};

extern u32 gUnk_03001A1C;
extern struct Player *gUnk_030019AC;

void sub_0804A4E0(struct Player *p);
void sub_0804A580(struct Player *p, s32 a);

static inline u8 near(void)
{
    u8 r = 0;
    if ((u16)(gUnk_030019AC->x04 - 0x198) <= 1)
        r = 1;
    return r;
}

u32 sub_08064FFC(struct Player *o)
{
    s16 *hb;

    ((struct AnimEntry *)o->xA0)->x30(o);
    if (!(gUnk_03001A1C & 0x1000) && (o->x54 = (o->x54 + 1) & 0x7FFF, !near())) {
        sub_0804A4E0(o);
        sub_0804A580(o, 0);
    } else {
        o->x32 = 0;
        o->x30 = 0;
    }
    hb = (s16 *)o->hitbox;
    o->boxLeft = o->x + hb[2];
    o->boxRight = o->x + hb[3];
    o->boxTop = o->y + hb[0];
    o->boxBottom = o->y + hb[1];
}
