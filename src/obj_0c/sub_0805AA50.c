#include "player.h"

struct AnimEntry {
    u8 pad_00[0x30];
    void (*x30)(struct Player *);
};

extern struct Player *gUnk_03001C78;
extern u32 gUnk_03001A1C;

void sub_0804A4E0(struct Player *p);
void sub_0804A580(struct Player *p, s32 a);

u32 sub_0805AA50(struct Player *p)
{
    struct Player *q = p;
    s16 *hb;
    s16 t;

    ((struct AnimEntry *)p->xA0)->x30(p);
    t = gUnk_03001C78->x04;
    if (t == 0xC || t == 0x14 || t == 0xC)
        p->x54 = 600;
    if (!(gUnk_03001A1C & 0x1000)) {
        p->x54 = (p->x54 + 1) & 0x7FFF;
        sub_0804A4E0(p);
        sub_0804A580(q, 0);
    } else {
        p->x32 = 0;
        p->x30 = 0;
    }
    hb = (s16 *)p->hitbox;
    p->boxLeft = p->x + hb[2];
    p->boxRight = p->x + hb[3];
    p->boxTop = p->y + hb[0];
    p->boxBottom = p->y + hb[1];
}
