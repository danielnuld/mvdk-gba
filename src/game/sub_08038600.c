#include "global.h"

struct O {
    u16 x00;
    u8 pad_02[8];
    u8 x0A;
    u8 x0B;
    u8 pad_0C[0x18];
};
struct L {
    u32 x00;
    struct O o[1];
};
struct T {
    struct L *x00;
    u8 pad_04[4];
    u16 x08;
    u8 pad_0A[2];
};
struct Unk03000B90 {
    u8 pad_00[0x12];
    s16 x12;
};
extern s8 gUnk_03000B80;
extern u32 (*gUnk_03000924)[30];
extern struct Unk03000B90 gUnk_03000B90;
extern struct L gUnk_08706FC8;
extern struct T gUnk_080B5174;
extern struct T gUnk_080B5180;
extern struct T gUnk_080B512C[];

static inline void Mark(struct O *o)
{
    u32 a = o->x0A;
    u32 b;
    if ((s32)a > 0) {
        b = o->x0B;
        a--;
        b--;
        if (b > 0x1D)
            b = 0;
        if (gUnk_03000924[a][b] == 0)
            gUnk_03000924[a][b] = (o->x00 + 1) | 0x8000;
    }
}

void sub_08038600(void)
{
    struct O *o;
    struct T *t;
    s32 i;

    s8 *m = &gUnk_03000B80;
    struct L *l = &gUnk_08706FC8;
    for (o = l->o, i = 15; i >= 0; o++, i--)
        Mark(o);
    if (*m == 4)
        t = &gUnk_080B5174;
    else if (*m == 5)
        t = &gUnk_080B5180;
    else
        t = &gUnk_080B512C[gUnk_03000B90.x12];
    for (i = 0; i < t->x08; i++) {
        struct L *l = t->x00;
        Mark(&l->o[i]);
    }
}
