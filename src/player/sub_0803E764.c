#include "player.h"

struct AnimReq {
    u8 x00;
    u8 x01;
    u16 x02;
    u8 pad_04[0x1C];
    u32 x20;
    u8 pad_24[0x4];
};

void *memset(void *, int, u32);
void sub_0806F438(struct Player *);
void sub_0803E84C(struct Player *, struct AnimReq *, u32);

#define SWAP_X14_X92(o)                       \
    {                                         \
        s32 t = (o)->x14;                     \
        (o)->x14 = ((o)->x92 & 0x1FF) << 8;   \
        (o)->x92 = t >> 8;                    \
    }

void sub_0803E764(void)
{
    struct Player *o = gPlayer;
    struct AnimReq req;
    s16 i;

    struct AnimReq *r = &req;

    memset(r, 0, sizeof(*r));
    r->x02 = 1;
    req.x20 = 8;
    for (i = 0; i < 20; i++, o++) {
        if (o->x98 == 0)
            continue;
        if (o->x00 == 0xB8) {
            sub_0806F438(o);
        } else if (o->x00 == 0xBF) {
            switch (o->x04) {
            case 2:
                SWAP_X14_X92(o);
                sub_0803E84C(o, &req, 3);
                break;
            case 3:
                SWAP_X14_X92(o);
                sub_0803E84C(o, &req, 2);
                break;
            case 4:
                SWAP_X14_X92(o);
                sub_0803E84C(o, &req, 5);
                break;
            case 5:
                SWAP_X14_X92(o);
                sub_0803E84C(o, &req, 4);
                break;
            }
        }
    }
}
