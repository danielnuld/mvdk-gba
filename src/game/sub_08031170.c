#include "global.h"

struct HEnt {
    u8 x00;
    u8 x01;
    u8 x02;
    u8 lo:4;
    u8 hi:4;
};

struct H {
    u8 pad_00[0x60];
    s32 x60;
    s32 x64;
    s16 x68;
    s16 x6A;
    struct HEnt *x6C;
};

struct Src {
    u8 pad_00[0xB];
    u8 x0B;
    u8 x0C;
};

extern struct H gUnk_03000210;

void *sub_08034854(u32 size);
void CpuSet(const void *src, void *dst, u32 control);

static inline void init(struct H *h)
{
    u32 zero;
    void *p = sub_08034854(0xA0);
    h->x6C = p;
    zero = 0;
    CpuSet(&zero, p, 0x05000028);
    h->x60 = 0;
    h->x64 = 0;
    h->x68 = 0xFFFF;
    h->x6A = 0;
}

void sub_08031170(struct Src *a, u32 b, u32 c)
{
    struct H *h = &gUnk_03000210;
    if (h->x6C == NULL)
        init(h);
    if (h->x60 <= 0x27) {
        struct HEnt *e = &h->x6C[h->x60];
        h->x60++;
        e->lo = a->x0C;
        e->hi = a->x0B;
        e->x00 = b;
        e->x01 = c;
        e->x02 = 0;
    }
}
