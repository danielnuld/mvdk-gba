#include "global.h"

struct Tile {
    u8 pad[4];
    u8 type;
};

extern u8 gUnk_030009EC;
extern u8 gUnk_03001A30[];
extern s8 gUnk_03000BBC;
extern u8 gUnk_030008E4;
extern s32 gUnk_03000B4C;
extern s16 gUnk_08078214[][2];
extern u32 gUnk_03001A1C;
extern u32 gUnk_030009C0;

struct Tile *sub_08002390(s32 *a, s32 *b, s32 *c);
void sub_080020A4(s32 *p, struct Tile *t);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_08014A58(u32 a);
void sub_08031A64(s32 a, s32 x, s32 y);
void sub_080316D0(s32 a);
void sub_08031714(void);
void sub_080314D8(s32 a);

void sub_08003040(s32 left, s32 top, s32 right, s32 bottom)
{
    s32 xs[2];
    s32 p[2];
    s32 b;
    s32 st[2];
    s32 en[2];
    struct Tile *t;
    u32 found = 0;

    if (gUnk_03001A1C & 0x800000)
        return;
    st[0] = left >> 8;
    st[1] = top >> 8;
    en[0] = right >> 8;
    en[1] = bottom >> 8;

    for (xs[1] = st[1]; xs[1] < en[1]; xs[1] += 8) {
        for (xs[0] = st[0]; xs[0] < en[0]; xs[0] += 8) {
            t = sub_08002390(xs, p, &b);
            if (t == 0 || t->type < 0x1C || t->type > 0x1E) {
                if (t->type == 7) {
                    gUnk_030009EC = 1;
                    p[0] >>= 3;
                    p[1] >>= 3;
                    sub_080020A4(p, t);
                    sub_08071990(0x34, 8, 0x10, 0x40, 0, 0x80, 0);
                    if (gUnk_030009C0 != 2 && gUnk_03000BBC < 99)
                        sub_08014A58(1);
                }
            } else {
                gUnk_03001A30[t->type - 0x1C]++;
                if (t->type - 0x1C > 2)
                    gUnk_030008E4 |= 1 << (t->type - 0x1F);
                if (gUnk_03001A30[0] && gUnk_03001A30[1] && gUnk_03001A30[2])
                    sub_08071990(0x29, 8, 0x10, 0x40, 0, 0x80, 0);
                else if (gUnk_03001A30[3] && gUnk_03001A30[4] && gUnk_03001A30[5])
                    sub_08071990(0x52, 8, 0x10, 0x40, 0, 0x80, 0);
                else if (gUnk_03001A30[3] || gUnk_03001A30[4] || gUnk_03001A30[5])
                    sub_08071990(0x51, 8, 0x10, 0x40, 0, 0x80, 0);
                else
                    sub_08071990(0xD, 8, 0x10, 0x40, 0, 0x80, 0);
                if ((u8)(t->type - 0x1C) <= 5) {
                    gUnk_03000B4C += gUnk_08078214[t->type - 0x1C][0];
                    sub_08031A64(gUnk_08078214[t->type - 0x1C][1], p[0], p[1]);
                }
                gUnk_030009EC = 1;
                p[0] >>= 3;
                p[1] >>= 3;
                sub_080020A4(p, t);
                if (!found)
                    sub_080316D0(-1);
                found = 1;
            }
        }
    }
    if (found) {
        sub_08031714();
        sub_080314D8(-1);
    }
}
