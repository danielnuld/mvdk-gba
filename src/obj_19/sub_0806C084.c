#include "obj19.h"

extern struct OamData gUnk_03000EA0[];
extern u32 gUnk_03001A1C;
extern u32 gUnk_030019A0;
extern const u8 gUnk_081C2164[];
extern const u8 gUnk_081C1C68[];
extern const u8 gUnk_081C2094[];
extern const u8 gUnk_081C1A18[];

#define DMA3_SET(src, dst, ctrl)                        \
    {                                                   \
        volatile u32 *dma = (volatile u32 *)0x040000D4; \
        dma[0] = (u32)(src);                            \
        dma[1] = (u32)(dst);                            \
        dma[2] = (ctrl);                                \
        dma[2];                                         \
    }

#define PART_A                                                        \
    if (i & 1) {                                                            \
        DMA3_SET(gUnk_081C2094, &gUnk_03000EA0[*oamIndex], 0x84000002);     \
        gUnk_03000EA0[*oamIndex].tileNum = gUnk_030006E4->x194 & 0x3FF;                                 \
    } else {                                                                \
        DMA3_SET(gUnk_081C1A18, &gUnk_03000EA0[*oamIndex], 0x84000002);     \
        gUnk_03000EA0[*oamIndex].tileNum = gUnk_030006E4->x190;                                 \
    }

void sub_0806C084(u16 *oamIndex)
{
    u8 i;

    if (gUnk_030006E4->x00->x04 <= 8) {
        for (i = 0; i < 12; i++) {
            if ((gUnk_03001A1C & 0x20000000) || (gUnk_030019A0 & 0x40000)) {
                if (((gUnk_030006E4->x00->x34 & 1) ? i > 5 : i <= 5) || (gUnk_030019A0 & 0x40000)) {
                    if (i & 1) {
                        DMA3_SET(gUnk_081C2164, &gUnk_03000EA0[*oamIndex], 0x84000002);
                        gUnk_03000EA0[*oamIndex].tileNum = gUnk_030006E4->x19C + gUnk_030006E4->x1A4 * 4;
                    } else {
                        DMA3_SET(gUnk_081C1C68, &gUnk_03000EA0[*oamIndex], 0x84000002);
                        gUnk_03000EA0[*oamIndex].tileNum = gUnk_030006E4->x198 + gUnk_030006E4->x1A4 * 16;
                    }
                } else {
                    PART_A
                }
            } else {
                PART_A
            }            gUnk_03000EA0[*oamIndex].x = gUnk_030006E4->x120[i] >> 8;
            gUnk_03000EA0[*oamIndex].y = gUnk_030006E4->x150[i] >> 8;
            gUnk_03000EA0[*oamIndex].priority = 2;
            (*oamIndex)++;
        }
    }
}
