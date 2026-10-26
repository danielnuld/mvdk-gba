#include "player.h"

struct Unk84 {
    u8 pad_00[0xC];
    u32 x0C;
};

struct Unk34 {
    u8 pad_00[0x34];
    s8 x34;
    u8 pad_35[0x4F];
    struct Unk84 *x84;
};

extern struct Unk34 *gUnk_030019AC;
extern struct Unk34 *gUnk_03001C78;
extern u32 gUnk_03001A1C;

void sub_0804A4E0(struct Player *p);
void sub_0804A580(struct Player *p, s32 a);

u32 sub_08061390(struct Player *o)
{
    struct Player *p = o;
    s16 *hb;

    if ((gUnk_030019AC->x34 != 0 && !(gUnk_030019AC->x84->x0C & 0x1000000)) || gUnk_03001C78->x34 != 0) {
        ((void (*)(struct Player *))(*(u32 **)&p->xA0)[0x30 / 4])(o);
        if (!(gUnk_03001A1C & 0x1000))
            o->x54 = (o->x54 + 1) & 0x7FFF;
        sub_0804A4E0(o);
        if (!(gUnk_03001A1C & 0x1000)) {
            sub_0804A580(p, 0);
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
    return;
}
