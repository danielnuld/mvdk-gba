#include "player.h"

struct Unk28 {
    u8 x00;
    u8 pad_01;
    u16 x02;
    u8 pad_04[0x7];
    u8 x0B;
    u8 pad_0C[0x10];
    u32 x1C;
    u8 pad_20[0x8];
};

extern struct { u8 pad[0x20]; u32 x20; } gUnk_03000B90;
extern s8 gUnk_03000B80;

void *memset(void *, int, u32);
void sub_0803B300(struct Player *);
void sub_0803ED98(struct Player *, struct Unk28 *, s32);
void sub_0803E84C(struct Player *, struct Unk28 *, s32);

static inline void tail(struct Player *q, struct Unk28 *t, s32 n)
{
    u32 f = gUnk_03000B90.x20 & 2;
    struct Unk28 *u = t;

    if (f || gUnk_03000B80 == 4 || gUnk_03000B80 == 5) {
        sub_0803E84C(q, u, n);
        q->x5C &= 0xFFFFF3FF;
        q->x60 &= 0xBFF0FFFF;
    }
}

void sub_0803B3B4(struct Player *p, struct Player *q)
{
    struct Unk28 a;
    struct Unk28 b;
    struct Unk28 c;

    if (q->x00 == 0xB0) {
        sub_0803B300(p);
    } else if ((s8)p->x40 == 0) {
        struct Unk28 *s;
        struct Unk28 *t;

        s = &a;
        memset(s, 0, sizeof(*s));
        s->x00 = 0x25;
        s->x02 = 0x1B;
        s->x1C = 0x800;
        t = &b;
        memset(t, 0, sizeof(*t));
        t->x02 = 0x1F;
        sub_0803ED98(p, &a, 0x1B);
        tail(q, t, 0x1F);
    } else {
        struct Unk28 *s;
        struct Unk28 *t;

        s = &b;
        memset(s, 0, sizeof(*s));
        s->x00 = 0x25;
        s->x02 = 0x1F;
        s->x1C = 0x800;
        t = &c;
        memset(t, 0, sizeof(*t));
        t->x02 = 0x20;
        sub_0803ED98(p, s, 0x1F);
        tail(q, t, 0x20);
    }
}
