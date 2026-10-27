#include "global.h"

struct XY {
    s32 x;
    s32 y;
};

struct Rec {
    u16 tile;
    u16 x02;
    s16 x;
    s16 y;
};

struct Blk {
    u8 pad_00[0x18];
    u16 count;
    u8 pad_1A[2];
    u16 off;
};

extern u8 *gUnk_0807820C;
extern u8 *gUnk_08078210;
extern u8 gUnk_030008E8;

static inline void put(struct Blk *b, struct XY *q)
{
    u16 *dst = (u16 *)(gUnk_0807820C + 0x800C);
    struct Rec *r = (struct Rec *)((u8 *)b + (b->off + 0x20));
    struct Rec *end = r + b->count;
    for (; r < end; r++) {
        s32 y_ = r->y + q->y;
        s32 x_ = r->x + q->x;
        dst[((((y_ >> 5) << (gUnk_030008E8 + 5)) + (y_ & 0x1F)) << 5) + (((x_ >> 5) << 10) + (x_ & 0x1F))] = r->tile;
    }
}

void sub_08006A6C(s32 x, s32 y)
{
    struct XY xy;

    xy.x = x >> 3;
    xy.y = y >> 3;
    put(*(struct Blk **)(gUnk_08078210 + 0x308), &xy);
}
