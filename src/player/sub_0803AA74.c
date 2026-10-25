#include "player.h"

struct Action {
    u8 x00;
    u8 x01;
    s16 x02;
    u8 pad_04[0x20];
    void *check;
};

/* p->x84 */
struct ActionList {
    u8 count;
    u8 pad_01[0xB];
    u32 x0C;
    u8 pad_10[0x4];
    u16 x14;
    u8 pad_16[0xE];
    struct Action *actions;
};

struct AnimReq {
    u8 x00;
    u8 x01;
    u16 x02;
    u8 pad_04[0x24];
};

extern u8 gUnk_030019A4;
extern u8 gUnk_03001990;
extern u32 gUnk_03001A1C;
extern u8 gUnk_03001A60;

void *memset(void *, int, u32);
void sub_0803C9D4(struct Player *);
u8 sub_0803C650(struct Player *, struct Player *);
void sub_0803ED98(struct Player *, struct AnimReq *, u32);

#define LIST(o) ((struct ActionList *)(o)->x84)

struct Flags0C {
    u8 b0:1;
    u8 b1:1;
    u8 b2:1;
    u8 b3:1;
    u8 rest:4;
};
#define F0C(o) ((struct Flags0C *)&(o)->x0C)

void sub_0803AA74(void)
{
    struct Player *o = gPlayer;
    u8 i;
    s16 zero;

    for (i = 0, zero = 0; i < 20; i++, o++) {
        if (o->x98 != 1 || (o->x9A & 1))
            continue;
        if (o->xA8) {
            ((void (*)(struct Player *))o->xA8)(o);
            continue;
        }
        {
        struct Player *p = o;

        if (p->x0C & 8) {
            if (gUnk_030019A4 == 0) {
                if (gUnk_03001990 & 0x10) {
                    if ((u16)(p->x04 - 0x280) <= 8) {
                        s32 j;

                        for (j = 0; j < LIST(p)->count; j++) {
                            if (LIST(p)->actions[j].x00 == 0xDE) {
                                p->x3F = j;
                                p->x3A = LIST(p)->actions[j].x02;
                                sub_0803C9D4(p);
                                break;
                            }
                        }
                    } else {
                        gUnk_030019A4 = 0x10;
                    }
                }
                if (gUnk_030019A4 == 0 && (gUnk_03001990 & 0x20)) {
                    if ((u16)(p->x04 - 0x280) <= 8) {
                        struct AnimReq req;
                        struct AnimReq *r = &req;

                        memset(r, 0, sizeof(*r));
                        r->x02 = 0xAB;
                        sub_0803ED98(p, &req, 0xAB);
                    }
                    goto end;
                }
            }
            if (p->x0C & 4)
                sub_0803C9D4(p);
            p->x32 = zero;
            p->x30 = zero;
        } else if (o->x00 == 0) {
            if (sub_0803C650(o, o))
                goto end;
            if (gUnk_03001A1C & 0x1100)
                goto end;
            if (LIST(o)->x14 == 0)
                goto end;
            if (LIST(o)->x0C & 0x10000000)
                goto end;
            if (!(LIST(o)->x0C & 0x4000000)) {
                if (++o->x08 >= LIST(o)->x14) {
                    if (o->x60 & 1)
                        o->x08 = LIST(o)->x14 - 1;
                    else
                        o->x08 = 0;
                    F0C(p)->b1 = 1;
                }
            } else {
                if (o->x08 != 0 && --o->x08 != 0)
                    goto end;
                if (o->x60 & 1)
                    o->x08 = 0;
                else
                    o->x08 = LIST(o)->x14 - 1;
                F0C(p)->b1 = 1;
            }
            goto end;
            F0C(p)->b1 = 1;
        } else {
            if (sub_0803C650(o, o))
                goto end;
            if (gUnk_03001A60)
                goto end;
            if (gUnk_03001A1C & 0x101100)
                goto end;
            if (LIST(o)->x14 == 0)
                goto end;
            if (!(LIST(o)->x0C & 0x4000000)) {
                if (++o->x08 < LIST(o)->x14)
                    goto end;
                if (o->x60 & 1)
                    o->x08 = LIST(o)->x14 - 1;
                else
                    o->x08 = 0;
            } else {
                if (o->x08 != 0)
                    o->x08--;
                if (o->x08 < LIST(o)->x14)
                    goto end;
                if (o->x60 & 1)
                    o->x08 = 0;
                else
                    o->x08 = LIST(o)->x14 - 1;
            }
            F0C(p)->b1 = 1;
        }
    end:
        p->x5C &= 0xFFFFFF00;
        }
    }
}
