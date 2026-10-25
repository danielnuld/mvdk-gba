#include "player.h"

struct Pos {
    s32 x;
    s32 y;
};

struct ActionList {
    u8 x00;
    u8 x01;
};

#define ABS(v) ((v) >= 0 ? (v) : -(v))

extern struct Pos gUnk_03000398;
extern u8 gUnk_030003AD;
extern u8 gUnk_080B77F4[];

void sub_0802BC64(u8, u32);
void sub_080410B4(s32 slot, s32 sound, s32 c);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_08051300(struct Player *p)
{
    s32 x;
    struct Player *o;

    if (p->x35 != 0) {
        sub_0802BC64(p->x35 - 1, 2);
        p->x35 = 0;
        p->x5C &= ~0xFF;
        x = p->x + (((struct ActionList *)p->x84)->x01 << 7) - gUnk_03000398.x;
        if (ABS(x - 0x800) > 0x7FF)
            sub_0804A644(p, 0x1E, p->x40, gUnk_030003AD, gUnk_080B77F4);
        else
            sub_0804A644(p, 0x1F, p->x40, gUnk_030003AD, gUnk_080B77F4);
        sub_080410B4(p->x3D, 0x45, 0);
    } else if (p->x4C > 0 && (o = &gPlayer[p->x4C])->x00 == 0x96) {
        sub_0804A644(p, 0x22, p->x40, gUnk_030003AD, gUnk_080B77F4);
        p->x3A = 0;
    } else if (((p->x5C & 0xF0) >> 4) & 4) {
        p->x5C &= ~0xFF;
        if (gUnk_03000398.y < p->y)
            sub_0804A644(p, 5, p->x40, gUnk_030003AD, gUnk_080B77F4);
        else
            sub_0804A644(p, 6, p->x40, gUnk_030003AD, gUnk_080B77F4);
    }
}
