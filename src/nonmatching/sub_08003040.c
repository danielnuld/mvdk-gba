/* NONMATCHING: register allocation (ROM spills all four box scalars, keeps hit flag in sb and the ROM table address in sl) and stack layout (point/tile/idx below box) */
#include "global.h"

u8 *sub_08002390(s32 *point, s32 *tile, s32 *index);
void sub_080020A4(s32 *pos, u8 *obj);
void sub_08071990(u32, u32, u32, u32, u32, u32, u32);
void sub_08031A64(u32 a, s32 x, s32 y);
void sub_08014A58(u32);
void sub_080316D0(s32);
void sub_08031714(void);
void sub_080314D8(s32);

extern u32 gUnk_03001A1C;
extern u32 gUnk_030009C0;
extern u8 gUnk_030009EC;
extern u8 gUnk_03001A30[];
extern u8 gUnk_030008E4;
extern s8 gUnk_03000BBC;
extern s32 gUnk_03000B4C;
extern s16 gUnk_08078214[];
extern s16 gUnk_08078216[];

void sub_08003040(s32 x0, s32 y0, s32 x1, s32 y1)
{
    s32 point[2];
    s32 tile[2];
    s32 idx;
    s32 bx0, by0, bx1, by1;
    u8 *f;
    u8 hit = 0;

    if (gUnk_03001A1C & 0x800000)
        return;
    bx0 = x0 >> 8;
    by0 = y0 >> 8;
    bx1 = x1 >> 8;
    by1 = y1 >> 8;
    for (point[1] = by0; point[1] < by1; point[1] += 8) {
        for (point[0] = bx0; point[0] < bx1; point[0] += 8) {
            f = sub_08002390(point, tile, &idx);
            if (f == NULL || f[4] < 0x1C || f[4] > 0x1E) {
                if (f[4] == 7) {
                    gUnk_030009EC = 1;
                    tile[0] >>= 3;
                    tile[1] >>= 3;
                    sub_080020A4(tile, f);
                    sub_08071990(0x34, 8, 0x10, 0x40, 0, 0x80, 0);
                    if (gUnk_030009C0 != 2 && gUnk_03000BBC <= 0x62)
                        sub_08014A58(1);
                }
            } else {
                gUnk_03001A30[f[4] - 0x1C]++;
                if (f[4] - 0x1C > 2)
                    gUnk_030008E4 |= 1 << (f[4] - 0x1F);
                if (gUnk_03001A30[0] && gUnk_03001A30[1] && gUnk_03001A30[2]) {
                    sub_08071990(0x29, 8, 0x10, 0x40, 0, 0x80, 0);
                } else if (gUnk_03001A30[3] && gUnk_03001A30[4] && gUnk_03001A30[5]) {
                    sub_08071990(0x52, 8, 0x10, 0x40, 0, 0x80, 0);
                } else if (gUnk_03001A30[3] || gUnk_03001A30[4] || gUnk_03001A30[5]) {
                    sub_08071990(0x51, 8, 0x10, 0x40, 0, 0x80, 0);
                } else {
                    sub_08071990(0xD, 8, 0x10, 0x40, 0, 0x80, 0);
                }
                if ((u8)(f[4] - 0x1C) < 6) {
                    gUnk_03000B4C += *(s16 *)((u8 *)gUnk_08078214 + (f[4] - 0x1C) * 4);
                    sub_08031A64(*(s16 *)((u8 *)gUnk_08078216 + (f[4] - 0x1C) * 4), tile[0], tile[1]);
                }
                gUnk_030009EC = 1;
                tile[0] >>= 3;
                tile[1] >>= 3;
                sub_080020A4(tile, f);
                if (!hit)
                    sub_080316D0(-1);
                hit = 1;
            }
        }
    }
    if (hit) {
        sub_08031714();
        sub_080314D8(-1);
    }
}
