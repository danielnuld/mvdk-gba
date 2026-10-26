#include "global.h"

struct Rect {
    s32 x00;
    s32 x04;
    s32 x08;
    s32 x0C;
};

struct Q {
    s32 x00;
    s32 x04;
};

struct E {
    s32 x00;
    u8 x04;
    struct Q *x08;
};

struct G {
    u8 pad[0x1C];
    struct E *x1C;
};

struct T {
    u32 pad:16;
    u32 f:7;
    u32 rest:9;
};

struct Map {
    u8 pad_00[8];
    struct T tbl[0x1001];
    u16 a[0x1000];
    u16 b[0x1000];
};

extern struct Map *gUnk_0807820C;
extern struct G gUnk_030001E8;
extern s32 gUnk_03000B4C;

void sub_080310A8(struct E *e, s32 a);
void sub_08031A64(u32 a, s32 x, s32 y);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

void sub_08030E30(struct Rect *r)
{
    s32 prev;
    u32 y;
    u32 yEnd;
    u32 x;
    u32 w;
    s32 hit;

    prev = -1;
    hit = 0;
    y = (r->x04 >> 11) << 6;
    yEnd = (r->x0C >> 11) << 6;
    x = r->x00 >> 11;
    w = r->x08 >> 11;

    if (w > 0x3F) {
        w = 0x3F;
    }
    if (yEnd > 0xFBF) {
        yEnd = 0xFC0;
    }
    for (; y <= yEnd; y += 0x40) {
        u32 i = y + x;
        u32 end = y + w;
        for (; i <= end; i++) {
            struct Map *m = gUnk_0807820C;
            u32 a = m->a[i];
            u32 b = m->b[i];
            if (a == 3 && b != prev) {
                struct T *t = &m->tbl[b];
                struct E *q = gUnk_030001E8.x1C;
                struct E *qe = q + 7;
                for (; q < qe; q++) {
                    if (q->x00 == -1) {
                        q->x08->x00 = t->f;
                        q->x08->x04 = ((u8 *)t)[3];
                        sub_080310A8(q, 1);
                        hit = 1;
                        gUnk_03000B4C += 0x64;
                        sub_08031A64(0x64, q->x08->x00 << 3, q->x08->x04 << 3);
                        break;
                    }
                }
            }
            prev = b;
        }
    }
    if (hit) {
        sub_08071990(0x82, 8, 0x10, 0x40, 0, 0x80, 0);
    }
}
