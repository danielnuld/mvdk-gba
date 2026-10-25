#include "player.h"

struct AnimEntry {
    u8 pad_00[0x30];
    void (*x30)(struct Player *);
};

struct Act {
    u8 pad_00[0xC];
    u32 x0C;
};

extern struct Player *gUnk_030019AC;
extern struct Player *gUnk_03001C78;
extern u32 gUnk_03001A1C;

void sub_0804A4E0(struct Player *p);
void sub_0804A580(struct Player *p, s32 a);

u32 sub_080575F4(struct Player *p)
{
    struct Player *q = p;
    s16 *hb;

    if (((s8)gUnk_030019AC->x34 != 0 && !(((struct Act *)gUnk_030019AC->x84)->x0C & 0x1000000))
        || (s8)gUnk_03001C78->x34 != 0) {
        ((struct AnimEntry *)q->xA0)->x30(p);
        if (!(gUnk_03001A1C & 0x1000))
            p->x54 = (p->x54 + 1) & 0x7FFF;
        sub_0804A4E0(p);
        if (!(gUnk_03001A1C & 0x1000)) {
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
}
