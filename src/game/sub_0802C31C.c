#include "global.h"

struct Ent {
    u16 k;
    u16 z;
};

struct Tbl {
    u8 pad[0xC];
    struct Ent e[0x1000];
    u16 a[0x1000];
    u16 b[0x1000];
    u16 c[1];
};

struct Hdr {
    u8 pad[2];
    u16 x02;
    u8 x04;
};

struct Gfx {
    u8 pad[0x108];
    struct Hdr *e[1];
};

extern u16 gUnk_03001720;
extern u16 gUnk_030009E0;
extern struct Tbl *gUnk_0807820C;
extern struct Gfx *gUnk_08078210;
extern u8 gUnk_030009EC;
extern u8 gUnk_03000D3C;
extern s16 gUnk_03000D40;

void sub_08002160(s32 *pos);
void sub_080063E4(s32 *pos, s32 idx, u16 *dst);
void sub_080064D4(s32 *pos, struct Hdr *h, u16 *dst, u32 n);
void sub_08001BA4(s32 *pos, struct Hdr *h);
void sub_0801B50C(u32);

static inline u16 GetTile(s32 idx)
{
    return gUnk_0807820C->b[idx];
}

static inline u16 GetTileP(struct Tbl **p, s32 idx)
{
    return (*p)->b[idx];
}

void sub_0802C31C(void)
{
    struct Tbl **pt = &gUnk_0807820C;
    s32 xy[2];
    s32 xy2[2];
    s16 i;
    s32 j;
    s16 n = (s16)gUnk_03001720 >> 3;
    s16 y = (gUnk_030009E0 + 2) >> 3;

    for (i = 0; i < n; i++) {
        s32 yy = y, ii;
        u32 v;

        do { do { do { do { do { do { v = GetTileP(pt, j = yy * 64 + (ii = i)); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);

        if (v != 0) {
            u32 k = (*pt)->e[v - 1].k;
            struct Gfx *g = gUnk_08078210;

            if (g->e[k - 1]->x04 == 0x28) {
                struct Hdr *h0 = g->e[k];

                xy[0] = ii;
                xy[1] = yy - h0->x02 + 1;
                sub_08002160(xy);
                sub_080063E4(xy, k, (*pt)->c);
                gUnk_030009EC = 1;
                sub_0801B50C(0x28);
                gUnk_03000D3C = 1;
            } else if (gUnk_03000D3C == 2) {
                y = (gUnk_030009E0 + 2) >> 3;
                for (; y < gUnk_03000D40; y++) {
                    u32 v2 = GetTile(j = y * 64 + i);

                    if (v2 != 0) {
                        u32 k2 = gUnk_0807820C->e[v2 - 1].k;
                        struct Gfx *g2 = gUnk_08078210;

                        if (g2->e[k2 - 1]->x04 == 0x29) {
                            struct Hdr *h = g2->e[k2];

                            xy2[0] = i;
                            xy2[1] = y - h->x02 + 1;
                            sub_08002160(xy2);
                            sub_080063E4(xy2, k2, gUnk_0807820C->c);
                            sub_08001BA4(xy2, h);
                            if (GetTile(j = (y - h->x02) * 64 + i) == 0) {
                                h = gUnk_08078210->e[k2 + 2];
                                xy2[1] -= h->x02;
                                sub_080064D4(xy2, h, gUnk_0807820C->c, 6);
                            }
                            gUnk_030009EC = 1;
                        }
                    }
                }
                y = (gUnk_030009E0 + 2) >> 3;
            }
        }
    }
    if (gUnk_03000D3C == 2) {
        gUnk_03000D3C = 0;
        gUnk_03000D40 = (gUnk_030009E0 + 2) >> 3;
    }
}
