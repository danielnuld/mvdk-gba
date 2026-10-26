#include "global.h"

struct Msg {
    u32 a;
    u32 b;
    u32 x08;
    u8 pad_0c[12];
};

struct Ent {
    s32 n;
    u16 x04;
    u16 x06;
    u8 x08;
    u8 pad_09[1];
    u16 x0A;
    u16 x0C;
    u8 x0E;
    u8 pad_0f;
    u8 x10;
    u8 pad_11[3];
    struct Msg *msg;
};

struct Pool {
    u32 tab[0x22];
    u32 cnt;
    struct Ent *ents;
};

extern struct Pool gUnk_03001E50;
extern u16 gUnk_08669D6C[];
extern u32 gUnk_03001A1C;

s8 sub_08038DF4(u32, u32, u32, u16, u16, u32);
s32 sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

#define T gUnk_08669D6C
#define POOL gUnk_03001E50

static inline void setstate(u8 idx, int k)
{
    struct Ent *c = &POOL.ents[idx];
    if (c->n != k) {
        c->n = k;
        c->msg->x08 = POOL.tab[k];
        c->x04 = T[k];
    }
}

#define S(k) setstate(e - POOL.ents, k);

#define FX(a, ex, ey)                                                         sub_08038DF4(0x14, 0xBE, a, ex, ey, 0);                                   sub_08071990(0x84, 8, 0x10, 0x40, 0, 0x80, 0);

void sub_08070710(void)
{
    struct Ent *e;
    struct Ent *end;
    u8 k;
    if (!(gUnk_03001A1C & 0x2000))
        return;
    k = 0;
    e = POOL.ents;
    end = POOL.ents + POOL.cnt;
    if (e >= end)
        return;
    for (; e < end; e++, k++) {
        if (e->x04 != 0 && POOL.ents[k].x08 == 0) {
            e->x04--;
            continue;
        }
        if (POOL.ents[k].x08 != 0)
            POOL.ents[k].x08 = 0;
        if (e->x0E == 0) {
            if (e->x10 != 0) {
                if (e->n == 0) {
                    S(2)
                } else if (e->n == 2) {
                    S(3)
                } else if (e->n == 3) {
                    S(4)
                    FX(2, e->x0A - 4, e->x0C + 8)
                } else if (e->n == 4) {
                    S(5)
                } else if (e->n == 5) {
                    S(1)
                } else if (e->n == 1) {
                    S(6)
                } else if (e->n == 6) {
                    S(9)
                } else if (e->n == 9) {
                    S(0xA)
                } else if (e->n == 0xA) {
                    S(0xB)
                    FX(6, e->x0A - 1, e->x0C - 2)
                } else if (e->n == 0xB) {
                    S(0xC)
                } else if (e->n == 0xC) {
                    S(8)
                } else if (e->n == 8) {
                    S(0xD)
                } else if (e->n == 0xD) {
                    S(0x10)
                } else if (e->n == 0x10) {
                    S(0x11)
                } else if (e->n == 0x11) {
                    S(0x12)
                    FX(0xA, e->x0A + 8, e->x0C - 3)
                } else if (e->n == 0x12) {
                    S(0x13)
                } else if (e->n == 0x13) {
                    e->x10 = 0;
                }
            } else {
                if (e->n == 0x13) {
                    S(0xE)
                } else if (e->n == 0xE) {
                    S(6)
                } else if (e->n == 6) {
                    S(9)
                } else if (e->n == 9) {
                    S(0xA)
                } else if (e->n == 0xA) {
                    S(0xB)
                    FX(6, e->x0A - 1, e->x0C - 2)
                } else if (e->n == 0xB) {
                    S(0xC)
                } else if (e->n == 0xC) {
                    S(7)
                } else if (e->n == 7) {
                    S(0)
                    e->x10 = 1;
                }
            }
        } else {
            if (e->x10 != 0) {
                if (e->n == 0x1B) {
                    S(0x1D)
                } else if (e->n == 0x1D) {
                    S(0x1E)
                } else if (e->n == 0x1E) {
                    S(0x1F)
                    FX(4, e->x0A + 0x14, e->x0C + 8)
                } else if (e->n == 0x1F) {
                    S(0x20)
                } else if (e->n == 0x20) {
                    S(0x1C)
                } else if (e->n == 0x1C) {
                    S(0x14)
                } else if (e->n == 0x14) {
                    S(0x17)
                } else if (e->n == 0x17) {
                    S(0x18)
                } else if (e->n == 0x18) {
                    S(0x19)
                    FX(8, e->x0A + 0x11, e->x0C - 1)
                } else if (e->n == 0x19) {
                    S(0x1A)
                } else if (e->n == 0x1A) {
                    S(0x15)
                } else if (e->n == 0x15) {
                    S(0xD)
                } else if (e->n == 0xD) {
                    S(0x10)
                } else if (e->n == 0x10) {
                    S(0x11)
                } else if (e->n == 0x11) {
                    S(0x12)
                    FX(0xA, e->x0A + 8, e->x0C - 3)
                } else if (e->n == 0x12) {
                    S(0x13)
                } else if (e->n == 0x13) {
                    e->x10 = 0;
                }
            } else {
                if (e->n == 0x13) {
                    S(0xF)
                } else if (e->n == 0xF) {
                    S(0x14)
                } else if (e->n == 0x14) {
                    S(0x17)
                } else if (e->n == 0x17) {
                    S(0x18)
                } else if (e->n == 0x18) {
                    S(0x19)
                    FX(8, e->x0A + 0x11, e->x0C - 1)
                } else if (e->n == 0x19) {
                    S(0x1A)
                } else if (e->n == 0x1A) {
                    S(0x16)
                } else if (e->n == 0x16) {
                    S(0x1B)
                    e->x10 = 1;
                }
            }
        }
    }
}
