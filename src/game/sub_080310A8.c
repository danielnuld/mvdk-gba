#include "global.h"

struct Z {
    u8 pad[0xC];
    u8 x0C;
};

struct Q {
    s32 x00;
    s32 x04;
    struct Z *x08;
};

struct X {
    s32 x00;
    u8 x04;
    struct Q *x08;
};

extern struct {
    struct Z *z;
    u32 pad;
} gUnk_030001E8[];

void sub_08001BA4(struct Q *pos, struct Z *z);

void sub_080310A8(struct X *a, s32 b)
{
    if (a->x00 != b) {
        struct Q *q;
        struct Z *z;
        a->x00 = b;
        q = a->x08;
        z = gUnk_030001E8[b].z;
        q->x08 = z;
        a->x04 = z->x0C;
        sub_08001BA4(q, q->x08);
    }
}
