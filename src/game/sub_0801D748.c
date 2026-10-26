#include "player.h"

struct Unk0811C010 {
    u8 x00;
    u8 pad01[0x23];
};

extern u8 *gUnk_030000D0;
extern u8 *gUnk_030000D8;
extern const struct Unk0811C010 gUnk_0811C010[];
extern const u8 gUnk_0811C1C8[];
extern const u8 gUnk_0811C1C0[];
extern const struct Unk0811C010 gUnk_0811F5F4[];
extern const u8 gUnk_0811F7AC[];
extern const u8 gUnk_0811F7A4[];
extern struct OamData gUnk_03000EA0[];

#define DMA3_SET(src, dst, ctrl) { volatile u32 *dma = (volatile u32 *)0x040000D4; dma[0] = (u32)(src); dma[1] = (u32)(dst); dma[2] = (ctrl); dma[2]; }

#define ICON_HEAD(tbl, gfx, tpl, shift, ctrl)                                                  \
    DMA3_SET(gfx + (tbl[gUnk_030000D0[3]].x00 << (shift)), *vram + 0x06010000, ctrl);        \
    DMA3_SET(tpl, &gUnk_03000EA0[*idx], 0x84000002);                                          \
    gUnk_03000EA0[*idx].x = *t1;                                                              \
    *(u8 *)&gUnk_03000EA0[*idx] = *t2;                                                        \
    gUnk_03000EA0[*idx].tileNum = gUnk_03000EA0[*idx].tileNum + *tile;                        \
    gUnk_03000EA0[*idx].priority = 1;

#define ICON_TAIL(vadd, tadd)                                                                 \
    (*idx)++;                                                                                 \
    *vram += vadd;                                                                            \
    *tile += tadd;                                                                            \
    DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);

#define ICON(type)                                                                            \
    if ((type) == 1) {                                                                        \
        ICON_HEAD(gUnk_0811C010, gUnk_0811C1C8, gUnk_0811C1C0, 11, 0x84000200)                \
        gUnk_03000EA0[*idx].paletteNum = 4;                                                   \
        ICON_TAIL(0x800, 0x40)                                                                \
    } else if ((type) == 2) {                                                                 \
        ICON_HEAD(gUnk_0811C010, gUnk_0811C1C8, gUnk_0811C1C0, 11, 0x84000200)                \
        gUnk_03000EA0[*idx].paletteNum = gUnk_030000D0[0xB];                                  \
        ICON_TAIL(0x800, 0x40)                                                                \
    } else if ((type) == 3) {                                                                 \
        ICON_HEAD(gUnk_0811F5F4, gUnk_0811F7AC, gUnk_0811F7A4, 12, 0x84000400)                \
        ICON_TAIL(0x1000, 0x80)                                                               \
    } else if ((type) == 4) {                                                                 \
        ICON_HEAD(gUnk_0811C010, gUnk_0811C1C8, gUnk_0811C1C0, 11, 0x84000200)                \
        gUnk_03000EA0[*idx].paletteNum = gUnk_030000D0[0xB];                                  \
        ICON_TAIL(0x800, 0x40)                                                                \
    } else if ((type) == 5) {                                                                 \
        ICON_HEAD(gUnk_0811C010, gUnk_0811C1C8, gUnk_0811C1C0, 11, 0x84000200)                \
        gUnk_03000EA0[*idx].paletteNum = gUnk_030000D0[0xB];                                  \
        ICON_TAIL(0x800, 0x40)                                                                \
    }

void sub_0801D748(u16 *idx, u16 *tile, u16 *vram, s32 *t1, s32 *t2)
{
    *t1 = 0x10;
    *t2 = gUnk_030000D0[0];
    ICON(gUnk_030000D8[0])
    *t1 = 0x58;
    *t2 = gUnk_030000D0[0];
    ICON(gUnk_030000D8[8])
    *t1 = 0xA0;
    *t2 = gUnk_030000D0[0];
    ICON(gUnk_030000D8[0x10])
}
