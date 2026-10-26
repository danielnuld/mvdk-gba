/* NONMATCHING: only the PUT loop's hoisted invariants: the ROM hoists xy.x (r8) in loop pass 1 and xy.y (ip, plain
 * ldr [sp, #4]) in pass 2, dst in sb. Reading xy.y through pxy gives that order but loads it via the pxy spill slot;
 * a plain xy.y read is hoisted in pass 1 (then xy.x lands in ip, xy.y in sb, dst in r8). */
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

struct Act {
    u8 pad_00[4];
    u8 type;
};

struct Cell {
    u8 pad_00[0xC];
    u16 id;
    u8 x0E : 7;
    u8 x0E7 : 1;
    u8 x0F;
};

struct Level {
    u8 pad_00[0x600C];
    u16 map[0x1000];
};

extern u8 *gUnk_0807820C;
extern u8 *gUnk_08078210;
extern s16 gUnk_03001720;
extern s16 gUnk_0300170C;
extern u8 gUnk_030008E8;
extern u8 gUnk_030009EC;

void sub_08001BA4(struct XY *xy, struct Blk *b);

struct Tab {
    u8 pad_00[0x108];
    u32 p[1];
};

#define PUT(r, xy, dst)                                                                           {                                                                                                 s32 y_ = r->y + pxy->y;                                                                         s32 x_ = r->x + xy.x;                                                                         dst[((((y_ >> 5) << (gUnk_030008E8 + 5)) + (y_ & 0x1F)) << 5) + (((x_ >> 5) << 10) + (x_ & 0x1F))] = r->tile;     }

void sub_08003EBC(u8 flag)
{
    s16 w, i, j, h;
    struct XY xy;
    struct XY *pxy;
    u32 id;
    s32 k;

    w = gUnk_03001720 >> 3;
    h = gUnk_0300170C >> 3;
    for (j = 0; j < h; j++) {
        for (i = 0; i < w; i++) {
            pxy = &xy;
            k = (j << 6) + i;
            id = ((struct Level *)gUnk_0807820C)->map[k];
            if (id != 0) {
                struct Cell *c = (struct Cell *)(gUnk_0807820C + (id - 1) * 4);
                u32 fl = c->id;
                struct Blk *b;
                struct Act *a = (struct Act *)((struct Tab *)gUnk_08078210)->p[fl - 1];
                struct Rec *r, *end;
                u16 *dst;

                if (fl & 0x8000)
                    continue;
                if (a->type == 0x39) {
                    xy.x = c->x0E;
                    pxy->y = c->x0F;
                    if (flag != 0)
                        b = (struct Blk *)((struct Tab *)gUnk_08078210)->p[fl - 5];
                    else
                        b = (struct Blk *)((struct Tab *)gUnk_08078210)->p[fl - 1];
                    dst = (u16 *)(gUnk_0807820C + 0x800C);
                    r = (struct Rec *)((u8 *)b + (b->off + 0x20));
                    end = r + b->count;
                    for (; r < end; r++) {
                        PUT(r, xy, dst);
                    }
                    sub_08001BA4(&xy, b);
                } else if (a->type == 0x3A) {
                    xy.x = c->x0E;
                    pxy->y = c->x0F;
                    if (flag != 0)
                        b = (struct Blk *)((struct Tab *)gUnk_08078210)->p[fl + 3];
                    else
                        b = (struct Blk *)((struct Tab *)gUnk_08078210)->p[fl - 1];
                    dst = (u16 *)(gUnk_0807820C + 0x800C);
                    r = (struct Rec *)((u8 *)b + (b->off + 0x20));
                    end = r + b->count;
                    for (; r < end; r++) {
                        PUT(r, xy, dst);
                    }
                    sub_08001BA4(&xy, b);
                }
            }
        }
    }
    gUnk_030009EC = 1;
}
