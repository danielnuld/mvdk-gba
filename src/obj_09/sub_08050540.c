#include "player.h"

struct Pos {
    s32 x;
    s32 y;
};

extern struct Player *gUnk_030019AC;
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

void sub_08050540(struct Player *p)
{
    s32 adx, ady;
    u16 anim;

    if (sub_080527DC(p)) {
        p->x3A = 0;
        return;
    }
    if (sub_08052A64(p)) {
        p->x3A = 0;
        return;
    }
    if (sub_08052F48(p, 0)) {
        p->x3A = 0;
        return;
    }
    adx = gUnk_03000398.x - p->x;
    if (adx < 0)
        adx = p->x - gUnk_03000398.x;
    ady = gUnk_03000398.y - p->y;
    if (ady < 0)
        ady = p->y - gUnk_03000398.y;
    if (gUnk_030003B9 == 0 && adx <= 0xBFF) {
        sub_0804A644(p, 3, p->x40, gUnk_030003AD, gUnk_080B77F4);
        p->x3A = 0;
        return;
    }
    if (sub_08053394(p, 0x100)) {
        if (gUnk_03000398.y + 0x2000 <= p->y) {
            sub_0804A644(p, 0x1C, p->x40, gUnk_030003AD, gUnk_080B77F4);
            p->x3A = 0;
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
        p->x3A = 0;
    }
    if (gUnk_03000398.x - p->x < 0) {
        if (p->x40 != 0) {
            sub_0804A644(p, 8, 1, gUnk_030003AD, gUnk_080B77F4);
            p->x3A = 0;
        }
    } else {
        if (p->x40 != 1) {
            sub_0804A644(p, 8, 0, gUnk_030003AD, gUnk_080B77F4);
            p->x3A = 0;
        }
    }
    if ((u16)(p->x04 - 5) <= 1) {
        if (p->x0C & 1)
            p->x3A = 0;
        if (p->x43 == -1 && p->x3A <= 4 && p->x54 > 0) {
            sub_0804A644(p, 0xB, p->x40, gUnk_030003AD, gUnk_080B77F4);
            p->x3A++;
        }
    }
    anim = gUnk_030019AC->x04;
    if ((u16)(anim - 0x169) <= 0x2A) {
        if (anim != 0x17A)
            sub_0804A644(p, 4, p->x40, gUnk_030003AD, gUnk_080B77F4);
    } else if (ady <= 0x1FFF) {
        if (gUnk_03000398.y < p->y)
            sub_0804A644(p, 7, p->x40, gUnk_030003AD, gUnk_080B77F4);
        else if (gUnk_03000398.y - 0xA00 < p->y)
            sub_0804A644(p, 7, p->x40, gUnk_030003AD, gUnk_080B77F4);
    }
}
