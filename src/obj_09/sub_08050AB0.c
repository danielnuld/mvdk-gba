#include "player.h"

struct Pos {
    s32 x;
    s32 y;
};

extern struct Player *gUnk_030019AC;
extern u8 gUnk_03001AA0[];
extern s8 gUnk_030003B9;
extern struct Pos gUnk_03000398;
extern u8 gUnk_030003AD;
extern u8 gUnk_080B77F4[];

u8 sub_080527DC(struct Player *p);
u8 sub_08052A64(struct Player *p);
u8 sub_08052F48(struct Player *p, u32 a);
u8 sub_08053394(struct Player *p, u32 a);
u8 sub_08052C7C(struct Player *p, u32 type, u32 a);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

/* the frame index follows x0A (doubled), wrapped to the animation's frame count */
#define FRAME(p)                            {                                           (p)->x02 = (s8)(p)->x0A * 2;            if ((p)->x02 >= (p)->x03)                   (p)->x02 -= (p)->x03;           }

void sub_08050AB0(struct Player *p)
{
    s32 adx, ady, tx, x, dx;

    if (sub_08052A64(p))
        return;
    if (sub_080527DC(p))
        return;
    if (sub_08052F48(p, 0))
        return;
    adx = gUnk_03000398.x - p->x;
    if (adx < 0)
        adx = p->x - gUnk_03000398.x;
    ady = gUnk_03000398.y - p->y;
    if (ady < 0)
        ady = p->y - gUnk_03000398.y;
    if (gUnk_03001AA0[0x61] || (gUnk_030003B9 == 0 && adx <= 0xBFF)) {
        sub_0804A644(p, 3, p->x40, gUnk_030003AD, gUnk_080B77F4);
        return;
    }
    if (sub_08053394(p, 0x100)) {
        if (gUnk_03000398.y + 0x2000 <= p->y) {
            sub_0804A644(p, 0x1C, p->x40, gUnk_030003AD, gUnk_080B77F4);
            return;
        }
    } else if (sub_08052C7C(p, 0x96, 0x400)) {
        return;
    }
    if (adx > 0xE00) {
        if (gUnk_03000398.x - p->x < 0) {
            if (p->x40 == 0)
                sub_0804A644(p, 10, 0, gUnk_030003AD, gUnk_080B77F4);
            else
                sub_0804A644(p, 9, 1, gUnk_030003AD, gUnk_080B77F4);
        } else {
            if (p->x40 == 1)
                sub_0804A644(p, 10, 1, gUnk_030003AD, gUnk_080B77F4);
            else
                sub_0804A644(p, 9, 0, gUnk_030003AD, gUnk_080B77F4);
        }
        return;
    }
    tx = gUnk_03000398.x;
    x = p->x;
    dx = tx - x;
    if (dx < 0) {
        if (*(s16 *)&p->x36 != 0) {
            if (p->x40 != 0 && x - tx > 0x500) {
                sub_0804A644(p, 8, 1, gUnk_030003AD, gUnk_080B77F4);
                return;
            }
        } else if (p->x40 != 0) {
            sub_0804A644(p, 8, 1, gUnk_030003AD, gUnk_080B77F4);
            return;
        }
    } else {
        if (*(s16 *)&p->x36 != 0) {
            if (p->x40 != 1 && dx > 0x500) {
                sub_0804A644(p, 8, 0, gUnk_030003AD, gUnk_080B77F4);
                return;
            }
        } else if (p->x40 != 1) {
            sub_0804A644(p, 8, 0, gUnk_030003AD, gUnk_080B77F4);
            return;
        }
    }
    if (p->x54 > 0x14) {
        if (ady > 0x2000) {
            if (gUnk_03000398.y < p->y)
                sub_0804A644(p, 5, p->x40, gUnk_030003AD, gUnk_080B77F4);
            else
                sub_0804A644(p, 6, p->x40, gUnk_030003AD, gUnk_080B77F4);
            FRAME(p);
        } else if (gUnk_03000398.y - 0xA00 > p->y) {
            sub_0804A644(p, 6, p->x40, gUnk_030003AD, gUnk_080B77F4);
            FRAME(p);
        }
    } else if ((u16)(gUnk_030019AC->x04 - 0x169) <= 0x2A) {
        sub_0804A644(p, 4, p->x40, gUnk_030003AD, gUnk_080B77F4);
        FRAME(p);
    }
}
