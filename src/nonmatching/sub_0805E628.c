/* NONMATCHING: registers only - first block: ROM keeps r0 free, pointer in r2 and temp r1, ours r1 and r0 */
#include "player.h"

struct ActList {
    u8 pad_00[0xC];
    u32 xC;
};

extern struct Player *gUnk_030019AC;
extern struct Player *gUnk_03001C78;
extern u32 gUnk_03001A1C;
extern u16 gUnk_030005DE;
extern u8 gUnk_030005DC;
extern s32 gUnk_030005D8;

void sub_0804A4E0(struct Player *);
void sub_0804A580(struct Player *, u32);

void sub_0805E628(struct Player *o)
{
    struct Player *q = o;
    s16 *h;
    struct Player *p;

    p = gUnk_030019AC;
    if (((s8)p->x34 == 0 || (((struct ActList *)p->x84)->xC & 0x1000000))
        && (s8)gUnk_03001C78->x34 == 0)
        return;
    ((void (*)(struct Player *))(*(u32 **)&q->xA0)[0xC])(o);
    if (!(gUnk_03001A1C & 0x1000)) {
        o->x54 = (o->x54 + 1) & 0x7FFF;
        if (gUnk_030005DE != 0)
            gUnk_030005DE--;
        if (gUnk_030005DC != 0)
            gUnk_030005D8 += 0x40;
        else
            gUnk_030005D8 -= 0x40;
        if (gUnk_030005D8 > 0xC000)
            gUnk_030005DC = 0;
        else if (gUnk_030005D8 <= 0x1FFF)
            gUnk_030005DC = 1;
    }
    sub_0804A4E0(o);
    if (!(gUnk_03001A1C & 0x1000)) {
        sub_0804A580(q, 0);
    } else {
        o->x32 = 0;
        o->x30 = 0;
    }
    h = (s16 *)o->hitbox;
    o->boxLeft = o->x + h[2];
    o->boxRight = o->x + h[3];
    o->boxTop = o->y + h[0];
    o->boxBottom = o->y + h[1];
}
