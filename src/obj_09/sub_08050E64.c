#include "player.h"

struct Pos {
    s32 x;
    s32 y;
};

extern u8 gUnk_03001AA0[];
extern struct Pos gUnk_03000398;
extern u8 gUnk_030003AD;
extern u8 gUnk_080B77F4[];

u8 sub_08052A64(struct Player *p);
u8 sub_08052F48(struct Player *p, u32 a);
u8 sub_080527DC(struct Player *p);
u8 sub_08053394(struct Player *p, u32 a);
u8 sub_08053330(struct Player *p);
u8 sub_08052C7C(struct Player *p, u32 type, u32 a);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_08050E64(struct Player *p)
{
    s32 tx, dx, dy;

    if (sub_08052A64(p))
        return;
    if (sub_08052F48(p, 1))
        return;
    if (sub_080527DC(p))
        return;
    if (gUnk_03001AA0[0x61]) {
        sub_0804A644(p, 3, p->x40, gUnk_030003AD, gUnk_080B77F4);
        return;
    }
    if (sub_08053394(p, 0x100) && gUnk_03000398.y + 0x2000 <= p->y) {
        sub_0804A644(p, 0x1C, p->x40, gUnk_030003AD, gUnk_080B77F4);
        return;
    }
    if (sub_08053330(p)) {
        sub_0804A644(p, 0xD, p->x40, gUnk_030003AD, gUnk_080B77F4);
        return;
    }
    if (sub_08052C7C(p, 0x96, 0x400))
        return;
    tx = gUnk_03000398.x;
    dx = tx - p->x;
    if (dx < 0)
        dx = p->x - tx;
    dy = gUnk_03000398.y - p->y;
    if (dy < 0)
        dy = p->y - gUnk_03000398.y;
    if (((p->x5C & 0xF0) >> 4) & 0xA) {
        p->x5C &= ~0xFF;
        sub_0804A644(p, 0xD, p->x40, gUnk_030003AD, gUnk_080B77F4);
        return;
    }
    if (dx <= 0xBFF) {
        sub_0804A644(p, 7, p->x40, gUnk_030003AD, gUnk_080B77F4);
        return;
    }
    if (p->x30 < 0 && tx > p->x) {
        p->x40 ^= 1;
        p->oam.hFlip ^= 1;
    } else if (p->x30 > 0 && gUnk_03000398.x < p->x) {
        p->x40 ^= 1;
        p->oam.hFlip ^= 1;
    }
}
