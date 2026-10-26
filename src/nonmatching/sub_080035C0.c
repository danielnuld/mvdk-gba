/* NONMATCHING: control flow and pools right; frame 0x50 vs 0x48 and register/spill allocation differ (ROM keeps cell x/y in r8/sb for the paint loops, reloads xy through a pointer in the 0x400C loops) */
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
    u16 w;
    u16 h;
    u8 type;
    u8 pad_05[5];
    u8 kind;
    u8 pad_0B[4];
    u8 x0F;
    u8 pad_10[8];
    u16 count;
    u8 pad_1A[2];
    u16 off;
};

struct Cell {
    u8 pad_00[0xC];
    u16 id;
    u8 x0E : 7;
    u8 x0E7 : 1;
    u8 x0F;
};

struct Map {
    u8 pad[0x400C];
    u16 x400C[0x1000];
    u16 x600C[0x1000];
    u16 x800C[0x1000];
    u16 xA00C[0x1000];
    u32 xC00C;
};

extern struct Map *gUnk_0807820C;
extern u8 *gUnk_08078210;
extern s16 gUnk_03001720;
extern s16 gUnk_0300170C;
extern u8 gUnk_030008E8;
extern u8 gUnk_030009EC;
extern u16 gUnk_03000E60;

void sub_08001BA4(struct XY *xy, struct Blk *b);
u8 *sub_080064A0(u8 *p);
void sub_080316D0(s32 a);
void sub_08031714(void);
void sub_080314D8(s32 a);

#define TAB(n) (((struct Blk **)(gUnk_08078210 + 0x108))[n])

#define POS(dst, x, y) \
    *(u16 *)((dst) + (((((y) >> 5) << (gUnk_030008E8 + 5)) + ((y) & 0x1F)) * 0x20 + ((x) >> 5) * 0x400 + ((x) & 0x1F)) * 2)

#define PAINT(b, px, py, dst) \
    r = (struct Rec *)((u8 *)(b) + ((b)->off + 0x20)); \
    end = r + (b)->count; \
    for (; r < end; r++) { \
        POS(dst, r->x + (px), r->y + (py)) = r->tile; \
    }

#define FILL(b, dst) \
    { \
        s32 w = (b)->w; \
        s32 h = (b)->h; \
        u8 *d = (dst); \
        u16 v = gUnk_03000E60; \
        struct XY *pxy = &xy; \
        s32 x, y; \
        for (y = xy.y; y < xy.y + h; y++) \
            for (x = pxy->x; x < cx + w; x++) \
                POS(d, x, y) = v; \
    }

s32 sub_080035C0(u8 flag)
{
    s16 w, h, i, j;
    struct XY xy;
    struct XY xy2;
    struct XY *pxy;
    struct Rec *r, *end;
    s32 ret;
    s16 k;

    w = gUnk_03001720 >> 3;
    h = gUnk_0300170C >> 3;
    sub_080316D0(-1);
    ret = 0;
    for (j = 0; j < h; j++) {
        for (i = 0; i < w; i++) {
            u32 id = gUnk_0807820C->x600C[j * 64 + i];

            if (id != 0) {
                struct Cell *c = (struct Cell *)((u8 *)gUnk_0807820C + (id - 1) * 4);
                u32 fl = c->id;
                struct Blk *a = TAB(fl - 1);
                s32 cx, cy;

                if (fl & 0x8000)
                    continue;
                if (a->x0F == 0)
                    continue;
                xy.x = cx = c->x0E;
                xy.y = cy = c->x0F;
                if (a->kind == 3) {
                    if (a->x0F - 8 != flag) {
                        u16 v;
                        u16 z = 0x10;

                        if (a->type == 0x18)
                            v = 0x4A08;
                        else if (a->type == 0x19)
                            v = 0x4A09;
                        else if (a->type == 0x1A)
                            v = 0x4A0A;
                        r = (struct Rec *)sub_080064A0((u8 *)a);
                        end = r + a->count;
                        for (; r < end; r++) {
                            u16 t = v;
                            if (r->y == 0)
                                t = z;
                            gUnk_0807820C->x400C[(r->y + xy.y) * 64 + (r->x + xy.x)] = t;
                        }
                    } else {
                        u16 v = 0x20B;
                        u16 z = 0;

                        r = (struct Rec *)sub_080064A0((u8 *)a);
                        end = r + a->count;
                        for (; r < end; r++) {
                            u16 t = v;
                            if (r->y == 0)
                                t = z;
                            gUnk_0807820C->x400C[(r->y + xy.y) * 64 + (r->x + xy.x)] = t;
                        }
                    }
                } else if (a->x0F == flag) {
                    u8 *dst = (u8 *)gUnk_0807820C->x800C;

                    PAINT(a, cx, cy, dst)
                    FILL(a, (u8 *)gUnk_0807820C->xA00C)
                    sub_08001BA4(&xy, a);
                } else {
                    struct Blk *b = TAB(fl);
                    u8 *dst = (u8 *)gUnk_0807820C->xA00C;

                    PAINT(b, cx, cy, dst)
                    FILL(b, (u8 *)gUnk_0807820C->x800C)
                    b = TAB(fl + 1);
                    dst = (u8 *)gUnk_0807820C->x800C;
                    PAINT(b, cx, cy, dst)
                    sub_08001BA4(&xy, b);
                }
            }
        }
    }
    for (k = 0; k < gUnk_0807820C->xC00C; k++) {
        struct Cell *c = (struct Cell *)((u8 *)gUnk_0807820C + k * 4);
        u32 fl = c->id;
        struct Blk *a;

        if (fl == 0 || (fl & 0x8000))
            continue;
        fl--;
        a = TAB(fl);
        if (a == 0 || a->kind != 3 || a->x0F <= 8)
            continue;
        xy2.x = c->x0E;
        pxy = &xy2;
        pxy->y = c->x0F;
        if (a->x0F - 8 != flag) {
            u8 *dst = (u8 *)gUnk_0807820C->x800C;

            PAINT(a, pxy->x, pxy->y, dst)
        } else {
            struct Blk *b = TAB(fl + 2);
            u8 *dst = (u8 *)gUnk_0807820C->x800C;

            PAINT(b, xy2.x, xy2.y, dst)
        }
    }
    sub_08031714();
    sub_080314D8(-1);
    gUnk_030009EC = 1;
    return ret;
}
