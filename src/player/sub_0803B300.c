#include "player.h"

/* an animation request (0x28 bytes) passed to sub_0803ED98 / sub_0803E84C */
struct AnimReq {
    u8 x00;
    u8 x01;
    u16 x02;
    u8 pad_04[0x18];
    u32 x1C;
    u8 pad_20[0x8];
};

void *memset(void *, int, u32);
void sub_0803ED98(struct Player *, struct AnimReq *, u32);
void sub_0803E84C(struct Player *, struct AnimReq *, u32);

void sub_0803B300(struct Player *p, struct Player *q)
{
    struct AnimReq *r;

    if ((s8)p->x40 == 0) {
        struct AnimReq a;
        struct AnimReq b;

        r = &a;
        memset(r, 0, sizeof(*r));
        r->x00 = 0x25;
        r->x02 = 0x1B;
        a.x1C = 0x800;
        r = &b;
        memset(r, 0, sizeof(*r));
        r->x02 = 0x1E;
        sub_0803ED98(p, &a, 0x1B);
        sub_0803E84C(q, r, 0x1E);
        q->x5C &= 0xFFFFF3FF;
        q->x60 &= 0xBFF0FFFF;
    } else {
        struct AnimReq a;
        struct AnimReq b;

        memset(&a, 0, sizeof(a));
        a.x00 = 0x25;
        a.x02 = 0x1F;
        a.x1C = 0x800;
        memset(&b, 0, sizeof(b));
        b.x02 = 0x1F;
        sub_0803ED98(p, &a, 0x1F);
        sub_0803E84C(q, &b, 0x1F);
        q->x5C &= 0xFFFFF3FF;
        q->x60 &= 0xBFF0FFFF;
    }
}
