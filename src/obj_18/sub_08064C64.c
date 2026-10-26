#include "obj18.h"

struct AnimReq {
    u8 pad[0x28];
};

extern u32 gUnk_030019A0;
extern u8 gUnk_08664610[];
extern struct AnimEntry gUnk_08664698[];

void *memset(void *, int, u32);
void sub_08039B64(u32 a);
s8 sub_08044238(struct Player *p, struct AnimReq *r);

void sub_08064C64(struct Player *o)
{
    struct AnimReq r;
    s32 x;

    memset(&r, 0, sizeof(r));
    x = o->x >> 8;
    if ((u32)(x + 0x20) > 0x130) {
        sub_08039B64(o->x3D);
    } else if (gUnk_030019A0 & 0x40000) {
        sub_0804A748(&gUnk_030006E0->act[0], o, 2, gUnk_08664610[gUnk_030006E0->x3A], gUnk_030006E0->x3E, gUnk_08664698);
        gUnk_030006E0->act[1].x0C = 0x8000;
        gUnk_030006E0->act[1].x11 = 2;
        gUnk_030006E0->act[1].x12 = 2;
        o->x60 = 0x8000;
    } else {
        if ((u32)(x - 1) <= 0xCF) {
            if (sub_08044238(o, &r) == 0) {
                o->x5C = 0;
                return;
            }
            sub_0804A748(&gUnk_030006E0->act[0], o, 1, o->x40, gUnk_030006E0->x3E, gUnk_08664698);
        }
        o->x5C = 0x100000;
    }
}
