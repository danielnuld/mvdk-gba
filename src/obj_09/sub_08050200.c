#include "player.h"

struct ActionList {
    u8 x00;
    u8 x01;
    u8 x02;
};

struct AnimEntry {
    u8 pad_00[0x34];
    void (*x34)(struct Player *);
};

struct Unk03000B90 {
    u8 pad_00[0x12];
    s16 x12;
};

extern struct Unk03000B90 gUnk_03000B90;
extern u32 gUnk_03001A1C;
extern u16 gUnk_030009E0;
extern u8 gUnk_030003AD;
extern struct AnimEntry gUnk_080B77F4[];
extern u32 gUnk_030019A0;
extern s16 gUnk_030003A8;

void sub_080410B4(s32 slot, s32 sound, s32 c);
void sub_0804A644(struct Player *p, s16 a, u8 b, u8 c, struct AnimEntry *e);
void sub_080532C0(struct Player *p);

u32 sub_08050200(struct Player *p)
{
    struct Player *o = p;

    if (gUnk_03000B90.x12 == 2 && p->x04 != 0x3A && (gUnk_03001A1C & 0x2000)
        && (p->y >> 8) + ((struct ActionList *)p->x84)->x02 > gUnk_030009E0) {
        sub_080410B4(p->x3D, 5, 0);
        sub_0804A644(p, 0x3A, p->x40, gUnk_030003AD, gUnk_080B77F4);
        if (!(gUnk_03001A1C & 0x8000))
            gUnk_03001A1C |= 0x2010800;
        gUnk_030019A0 |= 0x20000000;
        return;
    }
    if ((s8)p->x0F != 0 && p->x04 <= 0x38) {
        if (gUnk_030003A8 == -1) {
            sub_080532C0(p);
            return;
        }
        p->x0F = 0;
        ((struct AnimEntry *)o->xA0)->x34(p);
        return;
    }
    ((struct AnimEntry *)o->xA0)->x34(p);
    if (p->x0B < 0)
        p->x43 = -1;
}
