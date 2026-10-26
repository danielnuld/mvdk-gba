#include "global.h"

struct Obj {
    u8 pad[8];
    u32 x08;
};

struct Sel {
    u32 x00;
    u8 x04;
    u8 pad[3];
    struct Obj *x08;
};

struct Item {
    u8 pad[0xC];
    u8 x0C;
};

struct Pair {
    struct Item *a;
    u32 b;
};

extern struct Pair gUnk_03000170[];

void sub_08001BA4(struct Obj *o, u32 v);

void sub_0802D1DC(struct Sel *s, u32 i)
{
    if (s->x00 != i) {
        struct Obj *o;
        struct Item *it;

        s->x00 = i;
        o = s->x08;
        it = gUnk_03000170[i].a;
        o->x08 = (u32)it;
        s->x04 = it->x0C;
        sub_08001BA4(s->x08, s->x08->x08);
    }
}
