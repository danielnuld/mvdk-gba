/* NONMATCHING: 1 compare differs. In the "old == 0x16F && cur == old" test the ROM sign-extends cur
 * ("lsls/asrs r0, r2, #0x10; cmp r0, r8"); here it compares the u16 directly ("cmp r2, r8"). Every way of making
 * that compare signed tried so far lets gcc hoist the shift and breaks the neighbouring blocks. The cast mix
 * (u16 cur with (s16) only in some compares) is a matching hack, not the real source. Lessons: no variable for
 * a->x1C or &p->x84, because GCSE creates the r6 / stack pseudos the ROM has. */
#include "player.h"

/* the current action set (p->x84) */
struct ActionList {
    u8 count;
    u8 pad_01[0x7];
    u32 x08;
    u32 x0C;
    u8 pad_10[0x4];
    u16 x14;
};

/* an action request */
struct Action {
    u8 x00;
    u8 pad_01[0xF];
    u8 x10;
    u8 pad_11;
    s16 x12;
    s16 x14;
    u8 pad_16[0x6];
    u32 x1C;
    u32 x20;
};

struct Oam {
    u32 attr01;
    u32 attr2;
};

/* one animation (0x18 bytes) of an object kind */
struct AnimEntry {
    struct ActionList *list; /* -> p->x84 */
    u32 frames;              /* -> p->x88 */
    struct Oam *oam;         /* copied to p->x7C, kept in p->x8C */
    u32 x0C;                 /* -> p->x94 */
    u8 pad_10[0x8];
};

/* what sub_08038D1C returns for an object kind */
struct AnimTable {
    struct AnimEntry *entries;
    u8 pad_04[0x2];
    u8 palette;
    u8 pad_07[0x3];
    u16 count;
};

struct OamBits {
    u32 y:8;
    u32 affine:2;
    u32 objMode:2;
    u32 mosaic:1;
    u32 bpp:1;
    u32 shape:2;
    u32 x:9;
    u32 unused:3;
    u32 hflip:1;
    u32 vflip:1;
    u32 size:2;
};

struct Nibbles {
    u8 lo:4;
    u8 hi:4;
};

extern struct Player *gUnk_030019AC;
extern u32 gUnk_03001A1C;
extern u8 gUnk_03001A50;
extern u32 gUnk_030019A0;
extern u32 gUnk_03001938;
extern u32 gUnk_03001968;
extern u8 gUnk_03001A60;
extern u8 gUnk_03001A40;
extern u8 gUnk_03001B68;
extern u8 gUnk_03001B74;
extern u8 gUnk_03001B5C;
extern u8 gUnk_03001B64;
extern u8 gUnk_03001B50;
extern u8 gUnk_03001990;

struct AnimTable *sub_08038D1C(u8);
void sub_0803E1F4(struct Player *, struct Action *);
void sub_0804AB60(void);
void sub_08071990(u32, u32, u32, u32, u32, u32, u32);
void sub_0803E69C(struct Player *, struct Action *);
u8 sub_08038DF4(u32, u32, u32, u32, u32, u32);
void sub_0803E32C(struct Player *, struct Action *);
void sub_08039B64(u32);
void sub_0803E444(struct Player *, struct Action *, s32);
void sub_0803E128(u32, u32);
void sub_0803DD20(struct Player *, struct AnimEntry *, struct Action *);

#define OAM(p) ((struct OamBits *)&(p)->x7C)
#define X81(p) ((struct Nibbles *)((u8 *)(p) + 0x81))

#define UNLINK(g)                                                     \
    if (g) {                                                          \
        struct Player *q = &gPlayer[gPlayer[g].x48];                  \
        if (q->x04 == 0xD)                                            \
            sub_0803E128(q->x3D, 0xC);                                \
        else if (q->x04 == 0x11)                                      \
            sub_0803E128(q->x3D, 0x10);                               \
    }

void sub_0803ED98(struct Player *p, struct Action *a, u16 n)
{
    struct AnimTable *t = sub_08038D1C(p->x00);
    struct AnimEntry *e;
    s32 old;

    if (t->count <= (s16)n)
        return;
    if (a->x20 & 0x400) {
        if ((s8)gUnk_030019AC->x43 > 0)
            gUnk_030019AC->y += -0x400;
        gUnk_030019AC->x43 = 0xFF;
        gUnk_030019AC->x4C = -1;
    }
    if (!(a->x1C & 0x800000))
        p->x50 = 0;
    if ((s8)p->x40 <= 1)
        p->x0A = p->x40;
    if (a->x1C & 0x40000000)
        gUnk_03001A1C |= 0x8000;
    if (a->x20 & 2)
        gUnk_03001A50 = 2;
    e = &t->entries[(s16)n];
    old = p->x04;
    p->x04 = n;
    if (a->x20 & 4) {
        p->x10 = p->x;
        p->x14 = p->y;
    }
    if (a->x1C & 8)
        sub_0803E1F4(p, a);
    *(struct Oam *)&p->x7C = *e->oam;
    X81(p)->hi = t->palette;
    OAM(p)->x = p->x >> 8;
    OAM(p)->y = p->y >> 8;
    p->x88 = e->frames;
    p->x94 = e->x0C;
    p->x8C = (u32)e->oam;
    p->x84 = (u32)e->list;
    if (a->x1C & 0x10000) {
        gUnk_03001A1C |= 0x2000;
        sub_0804AB60();
    }
    if (a->x1C & 0x20000) {
        gUnk_03001A1C |= 0x10000;
        gUnk_030019A0 |= 0x20000000;
        sub_08071990(0x78, 8, 0x10, 0x40, 0, 0x80, 0);
    } else if (a->x1C & 0x40000) {
        gUnk_03001A1C |= 0x20000;
        gUnk_030019A0 |= 0x20000000;
    } else if (a->x1C & 0x80000) {
        gUnk_03001A1C |= 0x40000;
        gUnk_030019A0 |= 0x20000000;
    }
    if (a->x1C & 0x2000) {
        gUnk_03001A1C |= 0x1000;
        gUnk_03001938 |= 0x2000;
        gUnk_03001968 = p->x3D;
        gUnk_03001A60 = 0x32;
    } else if (a->x1C & 0x4000) {
        gUnk_03001A1C |= 0x4300;
    } else if (a->x20 & 0x4000) {
        gUnk_03001A1C |= 0x1000000;
    } else if (a->x1C & 0x8000) {
        gUnk_03001A1C |= 0x1800;
        gUnk_03001A60 = 0xFA;
    } else if ((s32)a->x1C < 0) {
        gUnk_030019A0 |= 0x8000;
    }
    if (a->x1C & 0x40) {
        u32 g = a->x20 & 0x400000;

        if (g) {
            sub_0803E69C(p, a);
        } else {
            u32 h = a->x1C & 0x80;

            if (h) {
                p->x48 = sub_08038DF4(0xFF, a->x10, -1, (u16)((p->x + a->x12) >> 8), (u16)((p->y + a->x14) >> 8), g);
                gPlayer[p->x48].x48 = p->x3D;
            } else {
                p->x48 = sub_08038DF4(0xFF, a->x10, -1, (u16)(a->x12 >> 8), (u16)(a->x14 >> 8), h);
                gPlayer[p->x48].x48 = p->x3D;
            }
        }
    }
    if (a->x1C & 0x1000)
        sub_0803E32C(p, a);
    if (a->x1C & 0x400) {
        p->x5C |= 0x2000000;
    } else if ((s32)a->x1C < 0) {
        p->x5C &= ~0x2000000;
        if (p->x00 == 0) {
            if (gUnk_03001A1C & 1)
                gUnk_03001A1C |= 4;
            if (gUnk_03001A1C & 0x10)
                gUnk_03001A1C &= ~0x10;
        }
        sub_08039B64((u8)p->x48);
        p->x48 = -1;
    } else if (a->x1C & 0x800) {
        sub_0803E444(p, a, old);
    }
    if (a->x00 == 0x93 || a->x00 == 0x96 || a->x00 == 0x97) {
        gUnk_03001A40 = 0;
        {
        struct Player *q;
        p->x48 = (s8)p->x0B;
        p->x5C |= 0x2000000;
        q = &gPlayer[p->x48];
        if (((struct ActionList *)q->x84)->x08 & 0x20000)
            gUnk_03001A1C |= 0x10;
        gUnk_03001A1C |= 0x20;
        }
    }
    if (e->list->x08 & 0x40000000) {
        p->x5C |= 0x40000000;
        if (a->x20 & 0x200000)
            p->x02 = p->x03 - p->x02;
    } else {
        if (a->x1C & 0x200) {
            p->x5C &= ~0x40000000;
        } else if (a->x20 & 0x200000) {
            p->x5C &= ~0x40000000;
            p->x02 = p->x03 - p->x02;
        } else if (p->x5C & 0x40000000) {
            if (++p->x02 >= p->x03)
                p->x02 = 0;
            p->x5C &= ~0x40000000;
        } else {
            p->x5C &= ~0x40000000;
            p->x02 = 0;
        }
    }
    if (a->x1C & 0x2000000) {
        u16 cur = p->x04;

        if (old == 0x16F && cur == 0x170)
            p->x08--;
        else if (old == 0x192 && (s16)cur == 0x193)
            p->x08--;
        else if (old == 0x192 && (s16)cur == old)
            p->x08--;
        else if (old == 0x16F && cur == old)
            p->x08--;
        else if ((s16)cur != 0x193 && (s16)cur != 0x170 && !(old == 0x16F && (s16)cur == 0x16D)
                 && !(old == 0x192 && (s16)cur == 0x191) && !(((struct ActionList *)p->x84)->x0C & 0x4000000))
            p->x08++;
        if (p->x08 >= ((struct ActionList *)p->x84)->x14)
            p->x08 = ((struct ActionList *)p->x84)->x14 - 1;
    } else {
        p->x08 = 0;
    }
    if (a->x1C & 0x10000000) {
        gUnk_03001B68 = 0;
        gUnk_03001B74 = 0;
        gUnk_03001B5C = 0;
        UNLINK(gUnk_03001B64);
        UNLINK(gUnk_03001B50);
        gUnk_03001B64 = 0;
        gUnk_03001B50 = 0;
    }
    if (((struct ActionList *)p->x84)->x0C & 0x1000000)
        gUnk_030019A0 |= 0x20000000;
    if ((gUnk_03001A1C & 0x400) && (s32)p->x48 > 0)
        sub_0803E444(p, a, old);
    if (a->x1C & 0x4000000) {
        p->x0C &= 0xCF;
        if (gUnk_03001990 & 4)
            p->x0C |= 0x10;
        else if (gUnk_03001990 & 8)
            p->x0C |= 0x20;
    } else if (a->x20 & 0x40000) {
        p->x0C |= 0x10;
    } else if (a->x20 & 0x80000) {
        p->x0C |= 0x20;
    } else {
        p->x0C &= 0xCF;
    }
    if (!(a->x1C & 0x200) && !(a->x20 & 0x200000))
        p->x02 = 0;
    sub_0803DD20(p, e, a);
}
