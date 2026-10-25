#include "player.h"

struct AnimEntry {
    u8 pad_00[0x30];
    void (*x30)(struct Player *);
};

extern struct Player *gUnk_030019AC;
extern struct Player *gUnk_03001C78;
extern u16 gUnk_03000508;
extern u32 gUnk_03001A1C;

void sub_0804A4E0(struct Player *p);
void sub_0804A580(struct Player *p, s32 a);

u32 sub_0805BBD8(struct Player *o)
{
    struct Player *q = o;
    s16 *hb;

    if (((s8)gUnk_030019AC->x34 != 0 && !(((u32 *)gUnk_030019AC->x84)[3] & 0x1000000))
        || (s8)gUnk_03001C78->x34 != 0) {
        ((struct AnimEntry *)q->xA0)->x30(o);
        if (gUnk_03000508 != 0)
            gUnk_03000508 = gUnk_03000508 - 1;
        if (!(gUnk_03001A1C & 0x1000)) {
            o->x54 = (o->x54 + 1) & 0x7FFF;
        }
        sub_0804A4E0(o);
        if (!(gUnk_03001A1C & 0x1000)) {
            sub_0804A580(q, 0);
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
}
