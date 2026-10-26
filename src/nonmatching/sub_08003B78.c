/* NONMATCHING: tile lookup (inline GetTile, struct-typed table) and block selection now match the ROM shape; remaining: (fl - 1) * 4 shares fl * 4 with fl + 3 (ROM computes each index separately), the 0x1F mask is hoisted into ip so the frame is 0x24 instead of 0x20 and the xy.x/xy.y/dst loop registers differ */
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

extern u8 *gUnk_0807820C;
extern u8 *gUnk_08078210;
extern s16 gUnk_03001720;
extern s16 gUnk_0300170C;
extern u8 gUnk_030008E8;
extern u8 gUnk_030009EC;

void sub_08001BA4(struct XY *xy, struct Blk *b);
void sub_0803E764(void);

struct Tiles {
    u8 pad[0x600C];
    u16 t[0x1000];
};

struct Gfx {
    u8 pad[0x108];
    u32 e[1];
};

static inline u16 GetTile(s32 idx)
{
    return ((struct Tiles *)gUnk_0807820C)->t[idx];
}

#define PAINT(b)                                                                              \
    dst = gUnk_0807820C + 0x800C;                                                             \
    for (r = (struct Rec *)((u8 *)(b) + ((b)->off + 0x20)), end = r + (b)->count; r < end; r++) { \
        s32 y = r->y + xy.y;                                                                  \
        s32 x = r->x + xy.x;                                                                  \
        *(u16 *)(dst + (((((y >> 5) << (gUnk_030008E8 + 5)) + (y & 0x1F)) << 5) + (((x >> 5) << 10) + (x & 0x1F))) * 2) = r->tile; \
    }

void sub_08003B78(u8 flag)
{
    s16 w, h, i, j;
    struct XY xy;
    struct XY *pxy;
    u32 id;

    w = gUnk_03001720 >> 3;
    h = gUnk_0300170C >> 3;
    for (j = 0; j < h; j++) {
        for (i = 0; i < w; i++) {
            pxy = &xy;
            id = GetTile(j * 64 + i);
            if (id != 0) {
                struct Cell *c = (struct Cell *)(gUnk_0807820C + (id - 1) * 4);
                u32 fl = c->id;
                u32 *tab = ((struct Gfx *)gUnk_08078210)->e;
                u32 *pp = &tab[fl - 1];
                struct Act *a = (struct Act *)*pp;
                struct Blk *b;
                struct Rec *r, *end;
                u8 *dst;

                if (fl & 0x8000)
                    continue;
                if (a->type == 0x0A) {
                    xy.x = c->x0E;
                    pxy->y = c->x0F;
                    if (flag)
                        b = (struct Blk *)*pp;
                    else
                        b = (struct Blk *)tab[fl + 3];
                    PAINT(b)
                    sub_08001BA4(&xy, b);
                } else if (a->type == 0x0B) {
                    xy.x = c->x0E;
                    pxy->y = c->x0F;
                    if (flag)
                        b = (struct Blk *)*pp;
                    else
                        b = (struct Blk *)tab[fl - 5];
                    PAINT(b)
                    sub_08001BA4(&xy, b);
                } else if (a->type == 0x39) {
                    xy.x = c->x0E;
                    pxy->y = c->x0F;
                    b = (struct Blk *)tab[flag ? fl - 3 : fl - 7];
                    PAINT(b)
                    sub_08001BA4(&xy, b);
                } else if (a->type == 0x3A) {
                    xy.x = c->x0E;
                    pxy->y = c->x0F;
                    b = (struct Blk *)tab[flag ? fl - 3 : fl + 1];
                    PAINT(b)
                    sub_08001BA4(&xy, b);
                }
            }
        }
    }
    gUnk_030009EC = 1;
    sub_0803E764();
}
