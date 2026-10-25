#include "player.h"

struct ActionList {
    u8 pad_00[0x8];
    u32 x08;
    u32 x0C;
};

extern u8 gUnk_03001990;
extern u32 gUnk_03001A1C;

void sub_0803ACFC(struct Player *);

static inline u8 BoxesOverlap(s32 l1, s32 r1, s32 t1, s32 b1, s32 l2, s32 r2, s32 t2, s32 b2)
{
    if (r1 > l2 && l1 < r2 && t1 < b2 && b1 > t2)
        return 1;
    return 0;
}

static inline s8 FindOverlapping(struct Player *p)
{
    struct Player *o = gPlayer;
    s16 i;

    for (i = 1; i < 20; i++, o++) {
        if (o->x98) {
            struct Player *q = o;
            if (q->x00 == 5
                && BoxesOverlap(p->boxLeft + 0x200, p->boxRight - 0x200, p->boxTop, p->boxBottom,
                                q->boxLeft, q->boxRight, q->boxTop, q->boxBottom))
                return q->x3D;
        }
    }
    return -1;
}

u8 sub_08046624(struct Player *p, void *a)
{
    if (gUnk_03001990 & 0x20) {
        if (p->x0B != -1) {
            struct Player *o = &gPlayer[p->x0B];

            if (o->x00 == 5 && (((struct ActionList *)o->x84)->x08 & 0x1000)
                && (((struct ActionList *)o->x84)->x0C & 0x800000)) {
                o->x5C |= 0x100;
                sub_0803ACFC(o);
                gUnk_03001A1C = (gUnk_03001A1C | 0x100000) & ~0x400000;
                return 1;
            }
        } else {
            s8 id = FindOverlapping(p);

            if (id > 0) {
                struct Player *o = &gPlayer[id];

                if ((((struct ActionList *)o->x84)->x08 & 0x1000) && (((struct ActionList *)o->x84)->x0C & 0x800000)) {
                    o->x5C |= 0x100;
                    sub_0803ACFC(o);
                    p->x0B = id;
                    gUnk_03001A1C = (gUnk_03001A1C | 0x100000) & ~0x400000;
                    return 1;
                }
            }
        }
    }
    return 0;
}
