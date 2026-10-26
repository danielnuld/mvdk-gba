#include "player.h"

struct AnimFn {
    u8 pad_00[0x30];
    void (*x30)(struct Player *);
};

extern struct Player *gUnk_030019AC;
extern struct Player *gUnk_03001C78;
extern u32 gUnk_03001A1C;

void sub_0804A4E0(struct Player *);
void sub_0804A580(struct Player *, s32);

s32 sub_08062780(struct Player *o)
{
    struct Player *p = o;

    if ((*(s8 *)&gUnk_030019AC->x34 && !(((u32 *)gUnk_030019AC->x84)[3] & 0x1000000)) || *(s8 *)&gUnk_03001C78->x34) {
        ((struct AnimFn *)p->xA0)->x30(o);
        if (!(gUnk_03001A1C & 0x1000))
            o->x54 = (o->x54 + 1) & 0x7FFF;
        sub_0804A4E0(o);
        if (!(gUnk_03001A1C & 0x1000))
            sub_0804A580(p, 0);
        else {
            o->x32 = 0;
            o->x30 = 0;
        }
        {
            s16 *h = (s16 *)o->hitbox;
            o->boxLeft = o->x + h[2];
            o->boxRight = o->x + h[3];
            o->boxTop = o->y + h[0];
            o->boxBottom = o->y + h[1];
        }
    }
}