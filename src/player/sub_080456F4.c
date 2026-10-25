#include "player.h"

struct Action {
    u8 pad_00[0x4];
    s16 x04;
};

extern u8 gUnk_03001990;
extern u8 gUnk_03001B50;
extern u8 gUnk_03001B5C;
extern u8 gUnk_03001B64;
extern u8 gUnk_03001B68;
extern u8 gUnk_03001B74;
extern struct Player *gUnk_030019AC;

u8 sub_08045374(struct Player *, struct Player *);
void sub_0803E128(s16 index, u16 frameNum);

#define LINKED(slot) (&gPlayer[gPlayer[slot].x48])
/* the linked object's animation is one of these (the 4/0xD vs 7/0x11 choice below) */
#define IS_X(v) ((v) == 10 || (v) == 12 || (v) == 11 || (v) == 2 || (v) == 3 || (v) == 4)

u8 sub_080456F4(struct Player *o, struct Action *a)
{
    struct Player *q;
    struct Player *e;
    u32 flag;
    u8 hit;

    if (a->x04 < 0) {
        if (gUnk_03001990 & 4) {
            u8 i;

            q = gPlayer;
            for (i = 0; i < 20; i++, q++) {
                if (q->x00 != 0x73 && q->x00 != 0xC5)
                    continue;
                if (o->x04 == 0x1A0) {
                    struct Player *l = LINKED(gUnk_03001B64);
                    s32 anim = l->x04;

                    if (anim == 0xD)
                        sub_0803E128(l->x3D, 0xC);
                    else if (anim == 0x11)
                        sub_0803E128(l->x3D, 0x10);
                    else
                        continue;
                    if (gUnk_03001B50) {
                        struct Player *l2 = LINKED(gUnk_03001B50);
                        s32 anim2 = l2->x04;

                        if (anim2 == 0xD)
                            sub_0803E128(l2->x3D, 0xC);
                        else if (anim2 == 0x11)
                            sub_0803E128(l2->x3D, 0x10);
                        else
                            continue;
                        gUnk_03001B64 = gUnk_03001B74;
                    }
                    gUnk_03001B50 = 0;
                    gUnk_03001B74 = 0;
                    gUnk_03001B5C = 0;
                    return 1;
                }
                if (gUnk_03001B64 == q->x3D)
                    continue;
                q->boxLeft += a->x04 << 8;
                hit = sub_08045374(o, q);
                q->boxLeft -= a->x04 << 8;
                if (!hit)
                    continue;
                flag = 1;
                if (gUnk_03001B64) {
                    gUnk_03001B50 = q->x3D;
                    gUnk_03001B74 = gUnk_03001B50;
                    gUnk_03001B5C = gUnk_03001B64;
                    e = LINKED(gUnk_03001B50);
                    if (e->x40 == 0 && LINKED(gUnk_03001B64)->x40 == 1)
                        flag = 0;
                    if (e->x40 != gUnk_030019AC->x40 && flag) {
                        if (IS_X(e->x04))
                            sub_0803E128(e->x3D, 4);
                        else
                            sub_0803E128(e->x3D, 7);
                    } else {
                        if (IS_X(e->x04))
                            sub_0803E128(e->x3D, 0xD);
                        else
                            sub_0803E128(e->x3D, 0x11);
                    }
                } else {
                    gUnk_03001B68 = 1;
                    gUnk_03001B64 = q->x3D;
                    gUnk_03001B74 = gUnk_03001B64;
                }
                e = LINKED(gUnk_03001B64);
                if ((e->x40 != gUnk_030019AC->x40 || gUnk_03001B50) && flag) {
                    if (IS_X(e->x04))
                        sub_0803E128(e->x3D, 4);
                    else
                        sub_0803E128(e->x3D, 7);
                } else {
                    if (IS_X(e->x04))
                        sub_0803E128(e->x3D, 0xD);
                    else
                        sub_0803E128(e->x3D, 0x11);
                }
                o->x4C = -1;
                return 1;
            }
        } else if (o->x04 == 0x1C2) {
            u8 i;

            q = gPlayer;
            for (i = 0; i < 20; i++, q++) {
                if (q->x00 != 0x73 && q->x00 != 0xC5)
                    continue;
                if (gUnk_03001B64 == q->x3D)
                    continue;
                q->boxLeft += a->x04 << 8;
                hit = sub_08045374(o, q);
                q->boxLeft -= a->x04 << 8;
                if (!hit)
                    continue;
                flag = 1;
                if (gUnk_03001B64) {
                    gUnk_03001B50 = q->x3D;
                    gUnk_03001B74 = gUnk_03001B50;
                    gUnk_03001B5C = gUnk_03001B64;
                    e = LINKED(gUnk_03001B50);
                    if (e->x40 == 0 && LINKED(gUnk_03001B64)->x40 == 1)
                        flag = 0;
                    if (e->x40 != gUnk_030019AC->x40 && flag) {
                        if (IS_X(e->x04))
                            sub_0803E128(e->x3D, 4);
                        else
                            sub_0803E128(e->x3D, 7);
                    } else {
                        if (IS_X(e->x04))
                            sub_0803E128(e->x3D, 0xD);
                        else
                            sub_0803E128(e->x3D, 0x11);
                    }
                } else {
                    gUnk_03001B68 = 1;
                    gUnk_03001B64 = q->x3D;
                    gUnk_03001B74 = gUnk_03001B64;
                }
                e = LINKED(gUnk_03001B64);
                if ((e->x40 != gUnk_030019AC->x40 || gUnk_03001B50) && flag) {
                    if (IS_X(e->x04))
                        sub_0803E128(e->x3D, 4);
                    else
                        sub_0803E128(e->x3D, 7);
                } else {
                    if (IS_X(e->x04))
                        sub_0803E128(e->x3D, 0xD);
                    else
                        sub_0803E128(e->x3D, 0x11);
                }
                o->x4C = -1;
                return 1;
            }
        }
    } else {
        if (gUnk_03001990 & 8) {
            u8 i;

            q = gPlayer;
            for (i = 0; i < 20; i++, q++) {
                if (q->x00 != 0x73 && q->x00 != 0xC5)
                    continue;
                if (o->x04 == 0x1A0) {
                    struct Player *l = LINKED(gUnk_03001B64);
                    s32 anim = l->x04;

                    if (anim == 0xD)
                        sub_0803E128(l->x3D, 0xC);
                    else if (anim == 0x11)
                        sub_0803E128(l->x3D, 0x10);
                    else
                        continue;
                    if (gUnk_03001B50) {
                        struct Player *l2 = LINKED(gUnk_03001B50);
                        s32 anim2 = l2->x04;

                        if (anim2 == 0xD)
                            sub_0803E128(l2->x3D, 0xC);
                        else if (anim2 == 0x11)
                            sub_0803E128(l2->x3D, 0x10);
                        else
                            continue;
                        gUnk_03001B64 = gUnk_03001B5C;
                    }
                    gUnk_03001B50 = 0;
                    gUnk_03001B74 = 0;
                    gUnk_03001B5C = 0;
                    return 1;
                }
                if (gUnk_03001B64 == q->x3D)
                    continue;
                q->boxRight += a->x04 << 8;
                hit = sub_08045374(o, q);
                q->boxRight -= a->x04 << 8;
                if (!hit)
                    continue;
                flag = 1;
                if (gUnk_03001B64) {
                    gUnk_03001B50 = q->x3D;
                    gUnk_03001B5C = gUnk_03001B50;
                    gUnk_03001B74 = gUnk_03001B64;
                    e = LINKED(gUnk_03001B50);
                    if (e->x40 == 1 && LINKED(gUnk_03001B64)->x40 == 0)
                        flag = 0;
                    if (e->x40 != gUnk_030019AC->x40 && flag) {
                        if (IS_X(e->x04))
                            sub_0803E128(e->x3D, 4);
                        else
                            sub_0803E128(e->x3D, 7);
                    } else {
                        if (IS_X(e->x04))
                            sub_0803E128(e->x3D, 0xD);
                        else
                            sub_0803E128(e->x3D, 0x11);
                    }
                } else {
                    gUnk_03001B68 = 1;
                    gUnk_03001B64 = q->x3D;
                    gUnk_03001B5C = gUnk_03001B64;
                }
                e = LINKED(gUnk_03001B64);
                if ((e->x40 != gUnk_030019AC->x40 || gUnk_03001B50) && flag) {
                    if (IS_X(e->x04))
                        sub_0803E128(e->x3D, 4);
                    else
                        sub_0803E128(e->x3D, 7);
                } else {
                    if (IS_X(e->x04))
                        sub_0803E128(e->x3D, 0xD);
                    else
                        sub_0803E128(e->x3D, 0x11);
                }
                o->x4C = -1;
                return 1;
            }
        } else if (o->x04 == 0x1C4) {
            u8 i;

            q = gPlayer;
            for (i = 0; i < 20; i++, q++) {
                if (q->x00 != 0x73 && q->x00 != 0xC5)
                    continue;
                if (gUnk_03001B64 == q->x3D)
                    continue;
                q->boxRight += a->x04 << 8;
                hit = sub_08045374(o, q);
                q->boxRight -= a->x04 << 8;
                if (!hit)
                    continue;
                flag = 1;
                if (gUnk_03001B64) {
                    gUnk_03001B50 = q->x3D;
                    gUnk_03001B5C = gUnk_03001B50;
                    gUnk_03001B74 = gUnk_03001B64;
                    e = LINKED(gUnk_03001B50);
                    if (e->x40 == 1 && LINKED(gUnk_03001B64)->x40 == 0)
                        flag = 0;
                    if (e->x40 != gUnk_030019AC->x40 && flag) {
                        if (IS_X(e->x04))
                            sub_0803E128(e->x3D, 4);
                        else
                            sub_0803E128(e->x3D, 7);
                    } else {
                        if (IS_X(e->x04))
                            sub_0803E128(e->x3D, 0xD);
                        else
                            sub_0803E128(e->x3D, 0x11);
                    }
                } else {
                    gUnk_03001B68 = 1;
                    gUnk_03001B64 = q->x3D;
                    gUnk_03001B5C = gUnk_03001B64;
                }
                e = LINKED(gUnk_03001B64);
                if ((e->x40 != gUnk_030019AC->x40 || gUnk_03001B50) && flag) {
                    if (IS_X(e->x04))
                        sub_0803E128(e->x3D, 4);
                    else
                        sub_0803E128(e->x3D, 7);
                } else {
                    if (IS_X(e->x04))
                        sub_0803E128(e->x3D, 0xD);
                    else
                        sub_0803E128(e->x3D, 0x11);
                }
                o->x4C = -1;
                return 1;
            }
        }
    }
    return 0;
}
