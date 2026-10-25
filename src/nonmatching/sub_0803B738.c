/* NONMATCHING: everything matches except one cross-jump near the end. In the ROM, the 0x400000 branch
 * (a8, anim 0x4F) shares the tail `movs r0,#0x6a..bl sub_08071990` with the 0x800000 branch (b 0803C272),
 * while agbcc here emits the call twice. Since ours is 10 bytes longer, the literal pool offsets after it
 * (C216 onward) and the end of the function shift too. Note the uninitialized `n` (stored at sp+0x1A0)
 * written to a2.x02 before it gets assigned: the ROM does this as well. */
#include "player.h"

struct Unk28 {
    u8 x00;
    u8 pad_01;
    u16 x02;
    u8 pad_04[0x18];
    u32 x1C;
    u8 pad_20[0x8];
};

struct Unk84 {
    u8 pad_00[0xC];
    u32 x0C;
};

struct Unk3000B90 {
    u8 pad_00[0x12];
    s16 x12;
    u8 pad_14[0xC];
    u32 x20;
};

extern u32 gUnk_03001938;
extern u32 gUnk_03001A1C;
extern u32 gUnk_030019A0;
extern struct Player *gUnk_030019AC;
extern struct Player *gUnk_03001998;
extern struct Unk3000B90 gUnk_03000B90;
extern u16 gUnk_030009E0;
extern u8 gUnk_03000D84;
extern struct Player *gUnk_03000D7C;
extern u8 gUnk_03001B54;
extern s8 gUnk_03001978;

void *memset(void *, int, u32);
u32 sub_08031740(s32 *);
void sub_08071990(s32, s32, s32, s32, s32, s32, s32);
void sub_0803ED98(struct Player *, struct Unk28 *, s16);
void sub_0803E84C(struct Player *, struct Unk28 *, s16);
void sub_08071E14(s32);
s8 sub_0803B64C(struct Player *);
u8 sub_0803B4BC(struct Player *, struct Player *);
void sub_0803B3B4(struct Player *, struct Player *);
void sub_0804138C(s32, s32, u16, u16);
void sub_080382EC(struct Player *, s32, s32, s32);

#define UNK84(p) ((struct Unk84 *)(p)->x84)

s32 sub_0803B738(struct Player *q, struct Player *p)
{
    struct Unk28 a0;
    struct Unk28 a1;
    struct Unk28 a2;
    struct Unk28 a3;
    struct Unk28 a4;
    struct Unk28 a5;
    struct Unk28 a6;
    struct Unk28 a7;
    struct Unk28 a8;
    struct Unk28 a9;
    u32 sl;
    s32 n;

    if (!(UNK84(p)->x0C & 0x1000000)) {
        sl = sub_08031740(&p->boxLeft);
        if (sl != 0) {
            sub_08071990(0x2C, 8, 0x10, 0x40, 0, 0x80, 0);
            if ((s8)p->x40 == 1) {
                struct Unk28 *s = &a0;
                memset(s, 0, sizeof(*s));
                s->x02 = 0x3E;
                s->x1C = 0x100800;
                sub_0803ED98(p, &a0, 0x3E);
            } else {
                struct Unk28 *s = &a1;
                memset(s, 0, sizeof(*s));
                s->x02 = 0x40;
                s->x1C = 0x200800;
                sub_0803ED98(p, s, 0x40);
            }
            return 1;
        }
        if (gUnk_03001938 & 0x100) {
            if ((s8)p->x40 == 0) {
                struct Unk28 *s, *t;
                struct Player *o;
                s = &a0;
                memset(s, 0, sizeof(*s));
                s->x02 = 0x198;
                t = &a1;
                memset(t, 0, sizeof(*t));
                t->x02 = 0x1B;
                o = gPlayer + p->x48;
                sub_0803E84C(o, t, 0x1B);
                o->x4C = -1;
                o->x5C &= 0xFFFFFF00;
                o->x = p->x;
                o->y = p->y;
                p->x48 = -1;
                gUnk_03001A1C &= ~0x60;
                sub_0803ED98(p, &a0, 0x198);
                p->x4C = -1;
                p->x5C &= 0xFFFFFF00;
                sub_08071E14(0x12);
                p->x46 = sl;
                gUnk_03001938 &= ~0x100;
            } else {
                struct Unk28 *s, *t;
                struct Player *o;
                s = &a2;
                memset(s, 0, sizeof(*s));
                s->x02 = 0x199;
                t = &a3;
                memset(t, 0, sizeof(*t));
                t->x02 = 0x1C;
                o = gPlayer + p->x48;
                sub_0803E84C(o, t, 0x1C);
                o->x4C = -1;
                o->x5C &= 0xFFFFFF00;
                o->x = p->x;
                o->y = p->y;
                p->x48 = -1;
                gUnk_03001A1C &= ~0x60;
                sub_0803ED98(p, s, 0x199);
                p->x4C = -1;
                p->x5C &= 0xFFFFFF00;
                sub_08071E14(0x12);
                p->x46 = sl;
                gUnk_03001938 &= ~0x100;
            }
            return 1;
        }
        if ((gUnk_030019A0 & 0x2000) && (gUnk_030019AC->y >> 8) == ((s32)gUnk_03001998->x14 >> 8)) {
            if (p->x04 == 0x23A || p->x04 == 0x23C)
                return sub_0803B64C(p);
            if (!(gUnk_030019A0 & 0x800) && (UNK84(p)->x0C & 0x4000)) {
                s32 px = p->x >> 8;
                s32 ox = (gUnk_03001998->x >> 8) + 0x10;
                if (px - ox >= 0) {
                    struct Unk28 *s = &a0;
                    memset(s, 0, sizeof(*s));
                    s->x02 = 0x23A;
                    s->x1C = 0x100800;
                    sub_0803ED98(p, &a0, 0x23A);
                    sub_08071E14(0x12);
                    p->x46 = 0;
                    return 1;
                } else {
                    struct Unk28 *s = &a1;
                    memset(s, 0, sizeof(*s));
                    s->x02 = 0x23C;
                    s->x1C = 0x100800;
                    sub_0803ED98(p, s, 0x23C);
                    sub_08071E14(0x12);
                    p->x46 = 0;
                    return 1;
                }
            }
        }
        if ((gUnk_03001938 & 0x200) && (UNK84(p)->x0C & 0x4000)) {
            if (p->x04 == 0x19A || p->x04 == 0x19D)
                return 1;
            sub_08071E14(0x12);
            sub_08071E14(0xE);
            p->x46 = 0;
            if ((s8)p->x0B != -1 && gPlayer[(s8)p->x0B].x00 == 0xB0) {
                if (p->x48 != -1) {
                    struct Unk28 *s, *t, *u;
                    struct Player *o;
                    s = &a0;
                    memset(s, 0, sizeof(*s));
                    s->x02 = 0xAB;
                    s->x1C = 0x800;
                    t = &a1;
                    memset(t, 0, sizeof(*t));
                    t->x02 = 0xCB;
                    t->x1C = 0x800;
                    o = gPlayer + p->x48;
                    u = &a2;
                    memset(u, 0, sizeof(*u));
                    u->x02 = 8;
                    sub_0803E84C(o, u, 8);
                    o->x5C &= 0xFFFFF3FF;
                    o->x60 &= 0xBFF0FFFF;
                    if ((s8)p->x40 == 0) {
                        sub_0803ED98(p, &a0, 0xAB);
                    } else {
                        sub_0803ED98(p, t, 0xCB);
                        return 1;
                    }
                } else {
                    struct Unk28 *s, *t;
                    if (p->x04 == 0xAB)
                        return 1;
                    if (p->x04 == 0xCB)
                        return 1;
                    s = &a3;
                    memset(s, 0, sizeof(*s));
                    s->x02 = 0xAB;
                    t = &a4;
                    memset(t, 0, sizeof(*t));
                    t->x02 = 0xCB;
                    if ((s8)p->x40 == 0)
                        sub_0803ED98(p, s, 0xAB);
                    else
                        sub_0803ED98(p, t, 0xCB);
                }
            } else {
                if (p->x48 != -1) {
                    struct Unk28 *s, *t, *u;
                    struct Player *o;
                    s = &a0;
                    memset(s, 0, sizeof(*s));
                    s->x02 = 0x1E;
                    s->x1C = 0x800;
                    t = &a1;
                    memset(t, 0, sizeof(*t));
                    t->x02 = 0x22;
                    t->x1C = 0x800;
                    o = gPlayer + p->x48;
                    u = &a2;
                    memset(u, 0, sizeof(*u));
                    u->x02 = 8;
                    sub_0803E84C(o, u, 8);
                    o->x5C &= 0xFFFFF3FF;
                    o->x60 &= 0xBFF0FFFF;
                    if ((s8)p->x40 == 0)
                        sub_0803ED98(p, &a0, 0x1E);
                    else
                        sub_0803ED98(p, t, 0x22);
                } else {
                    struct Unk28 *s, *t;
                    if (p->x04 == 0x1E)
                        return 1;
                    if (p->x04 == 0x22)
                        return 1;
                    s = &a3;
                    memset(s, 0, sizeof(*s));
                    s->x02 = 0x1E;
                    t = &a4;
                    memset(t, 0, sizeof(*t));
                    t->x02 = 0x22;
                    if ((s8)p->x40 == 0)
                        sub_0803ED98(p, s, 0x1E);
                    else
                        sub_0803ED98(p, t, 0x22);
                }
            }
            return 1;
        }
        if (gUnk_03000B90.x12 == 2 && (gUnk_03001A1C & 0x2000) && (p->y >> 8) + 0x20 > gUnk_030009E0) {
            sub_08071990(5, 8, 0x10, 0x40, 0, 0x80, 0);
            if ((s8)p->x40 == 0) {
                struct Unk28 *s = &a0;
                memset(s, 0, sizeof(*s));
                s->x02 = 0x48;
                s->x1C = 0x100800;
                sub_0803ED98(p, &a0, 0x48);
            } else {
                struct Unk28 *s = &a1;
                memset(s, 0, sizeof(*s));
                s->x02 = 0x4A;
                s->x1C = 0x200800;
                sub_0803ED98(p, s, 0x4A);
            }
            gUnk_030019A0 |= 0x20000000;
            p->x48 = -1;
            return 1;
        }
        if (gUnk_03000D84 != 0) {
            struct Player *o = gUnk_030019AC;
            struct Player *r = gUnk_03000D7C;
            if (o->boxRight > r->x && o->boxLeft < r->x + 0x2000 && o->y > r->y - 0xA00) {
                sub_08071990(5, 8, 0x10, 0x40, 0, 0x80, 0);
                if ((s8)p->x40 == 0) {
                    struct Unk28 *s = &a2;
                    memset(s, 0, sizeof(*s));
                    s->x02 = 0x48;
                    s->x1C = 0x100800;
                    sub_0803ED98(p, s, 0x48);
                } else {
                    struct Unk28 *s = &a3;
                    memset(s, 0, sizeof(*s));
                    s->x02 = 0x4A;
                    s->x1C = 0x200800;
                    sub_0803ED98(p, s, 0x4A);
                }
                p->x48 = -1;
                gUnk_030019A0 |= 0x20000000;
                return 1;
            }
        }
    }

    if (gUnk_030019A0 & 0x200) {
        struct Unk28 *s = &a0;
        memset(s, 0, sizeof(*s));
        s->x02 = 0x91;
        sub_0803ED98(p, &a0, 0x91);
        gUnk_030019A0 &= ~0x200;
        gUnk_030019AC->x -= 0x400;
        return 1;
    }
    if (gUnk_030019A0 & 0x400) {
        struct Unk28 *s = &a1;
        memset(s, 0, sizeof(*s));
        s->x02 = 0xB1;
        sub_0803ED98(p, s, 0xB1);
        gUnk_030019A0 &= ~0x400;
        gUnk_030019AC->x += 0x400;
        return 1;
    }
    if (p->x48 != -1 && gPlayer[p->x48].x00 == 0xC1) {
        gPlayer[p->x48].x5C &= 0xFBFFFFFF;
        gPlayer[p->x48].x48 = -1;
        p->x48 = -1;
        if (gUnk_03000B90.x20 & 2) {
            gUnk_03001B54 = 1;
            if ((s8)p->x40 == 0) {
                struct Unk28 *s = &a2;
                memset(s, 0, sizeof(*s));
                s->x02 = 0x1E4;
                s->x1C = 0x100800;
                sub_0803ED98(p, s, 0x1E4);
            } else {
                struct Unk28 *s = &a3;
                memset(s, 0, sizeof(*s));
                s->x02 = 0x1E6;
                s->x1C = 0x200800;
                sub_0803ED98(p, s, 0x1E6);
            }
        } else if ((s8)p->x40 == 0) {
            struct Unk28 *s = &a2;
            memset(s, 0, sizeof(*s));
            s->x02 = 0x4D;
            s->x1C = 0x120800;
            sub_0803ED98(p, s, 0x4D);
        } else {
            struct Unk28 *s = &a3;
            memset(s, 0, sizeof(*s));
            s->x02 = 0x4E;
            s->x1C = 0x220800;
            sub_0803ED98(p, s, 0x4E);
        }
        return 1;
    }
    if (!sub_0803B4BC(q, p) && (gUnk_03000B90.x20 & 1) && (gUnk_030019A0 & 0x80000)) {
        struct Unk28 *s = &a2;
        memset(s, 0, sizeof(*s));
        s->x02 = n;
        n = (s8)p->x40 == 0 ? 0x14 : 0x13;
        gUnk_030019A0 &= ~0x80000;
        sub_0803ED98(p, s, n);
        return 1;
    }
    if (gUnk_03001978 != 0) {
        s32 id;
        u32 fl;
        if (gUnk_03001978 == 1) {
            struct Player *o = gPlayer + p->x48;
            sub_08071990(0x28, 8, 0x10, 0x40, 0, 0x80, 0);
            sub_0803B3B4(p, o);
            gUnk_03001978 = 0;
            sub_0804138C(0xA, 0, p->x >> 8, p->y >> 8);
            return 1;
        }
        if (gUnk_03001978 == 2) {
            if ((s8)p->x40 == 0) {
                id = 0x1B;
                fl = 0x100800;
            } else {
                id = 0x1F;
                fl = 0x200800;
            }
        } else {
            if ((s8)p->x40 == 0) {
                id = 0x24;
                fl = 0x100800;
            } else {
                id = 0x27;
                fl = 0x200800;
            }
        }
        sub_080382EC(q, 4, 0, 0xA);
        if (UNK84(p)->x0C & 0x400) {
            struct Unk28 *s = &a2;
            memset(s, 0, sizeof(*s));
            s->x00 = 0x25;
            s->x02 = id;
            s->x1C = fl;
            sub_0803ED98(p, s, id);
            p->x48 = -1;
        } else {
            struct Unk28 *s = &a3;
            memset(s, 0, sizeof(*s));
            s->x00 = 0x25;
            s->x02 = id;
            sub_0803ED98(gUnk_030019AC, s, id);
            gUnk_030019AC->x48 = -1;
        }
        q->x99 = 1;
        sub_0804138C(0xA, 0, p->x >> 8, p->y >> 8);
        gUnk_03001978 = 0;
        return 1;
    }
    if (UNK84(p)->x0C & 0x1000000)
        return -1;
    if (gUnk_030019A0 & 0x2000000) {
        if ((s8)p->x40 == 0) {
            struct Unk28 *s = &a4;
            memset(s, 0, sizeof(*s));
            s->x02 = 0x24;
            s->x1C = 0x100800;
            sub_0803ED98(p, s, 0x32);
        } else {
            struct Unk28 *s = &a5;
            memset(s, 0, sizeof(*s));
            s->x02 = 0x27;
            s->x1C = 0x200800;
            sub_0803ED98(p, s, 0x34);
        }
        p->y = (p->y + 0x100) & ~0x7F;
    } else if (gUnk_030019A0 & 0x1000000) {
        if ((s8)p->x40 == 0) {
            struct Unk28 *s = &a6;
            memset(s, 0, sizeof(*s));
            s->x02 = 0x38;
            s->x1C = 0x100800;
            sub_0803ED98(p, s, 0x38);
        } else {
            struct Unk28 *s = &a7;
            memset(s, 0, sizeof(*s));
            s->x02 = 0x3A;
            s->x1C = 0x200800;
            sub_0803ED98(p, s, 0x3A);
        }
    } else if (gUnk_030019A0 & 0x400000) {
        struct Unk28 *s = &a8;
        memset(s, 0, sizeof(*s));
        s->x02 = 0x4F;
        s->x1C = 0x100800;
        sub_0803ED98(p, s, 0x4F);
        sub_08071990(0x6A, 8, 0x10, 0x40, 0, 0x80, 0);
    } else {
        struct Unk28 *s;
        if (!(gUnk_030019A0 & 0x800000))
            return -1;
        s = &a9;
        memset(s, 0, sizeof(*s));
        s->x02 = 0x50;
        s->x1C = 0x100800;
        sub_0803ED98(p, s, 0x50);
        p->x -= 0x200;
        sub_08071990(0x6A, 8, 0x10, 0x40, 0, 0x80, 0);
    }
    p->x48 = -1;
    return 1;
}
