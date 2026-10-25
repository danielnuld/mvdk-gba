#include "player.h"

struct AnimEntry {
    u8 pad_00[0x30];
    void (*x30)(struct Player *);
};

extern u32 gUnk_03001A1C;

void sub_0804FBAC(void);
void sub_0804A4E0(struct Player *p);
void sub_0804A580(struct Player *p, s32 a);
void sub_08050010(struct Player *p);
void sub_08003274(s32 left, s32 top, s32 right, s32 bottom);

u32 sub_08050164(struct Player *p)
{
    struct Player *q = p;
    s16 *hb;

    sub_0804FBAC();
    ((struct AnimEntry *)q->xA0)->x30(p);
    if (!(gUnk_03001A1C & 0x1000))
        p->x54 = (p->x54 + 1) & 0x7FFF;
    if (!(gUnk_03001A1C & 0x1000) || p->x04 > 0x37) {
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
    sub_08050010(p);
    sub_08003274(p->boxLeft, p->boxTop, p->boxRight, p->boxBottom);
}
