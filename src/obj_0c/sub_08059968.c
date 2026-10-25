#include "player.h"

struct AnimEntry {
    u8 pad_00[0x30];
    void (*x30)(struct Player *);
};

extern struct Player *gUnk_030019AC;
extern struct Player *gUnk_03001C78;
extern u16 gUnk_03000428;
extern u32 gUnk_03001A1C;
extern u16 gUnk_03000452;
extern u8 gUnk_03000455;
extern struct Player *gUnk_03001CB0[];
extern u8 gUnk_03001C90[];
extern u16 gUnk_08661378[];
extern u8 gUnk_03000454;

void sub_08059710(struct Player *o);
void sub_0804A4E0(struct Player *p);
void sub_0804A580(struct Player *p, s32 a);

u32 sub_08059968(struct Player *o)
{
    struct Player *q = o;
    u8 n;
    u16 i;
    s16 *hb;

    if (((s8)gUnk_030019AC->x34 != 0 && !(((u32 *)gUnk_030019AC->x84)[3] & 0x1000000))
        || (s8)gUnk_03001C78->x34 != 0) {
        ((struct AnimEntry *)q->xA0)->x30(o);
        if (gUnk_03000428 != 0)
            gUnk_03000428 = gUnk_03000428 - 1;
        if (!(gUnk_03001A1C & 0x1000)) {
            o->x54 = (o->x54 + 1) & 0x7FFF;
            sub_08059710(o);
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
        n = 0;
        for (i = 0; i < gUnk_03000452; i++) {
            if ((u16)gUnk_03001CB0[i]->x04 > 1 && gUnk_03001CB0[i]->x04 != 6 && gUnk_03001CB0[i]->x04 != 7)
                n++;
        }
        if (n < gUnk_03000455) {
            gUnk_03001C90[gUnk_03001CB0[gUnk_08661378[gUnk_03000454]]->x3D] = 1;
            gUnk_03000454++;
            if (gUnk_03000454 > 0x1F)
                gUnk_03000454 = 0;
        }
    }
}
