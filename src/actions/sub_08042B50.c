#include "player.h"

struct Unk03001AA0 {
    s32 x00[6];
    s32 x18[6];
    u8 pad_30[0x31];
    u8 x61[6];
    u8 x67;
    u8 pad_68;
    u8 x69;
    u8 pad_6A[2];
    u32 x6C;
    u32 x70;
    u8 pad_74[8];
    const void *x7C;
};

extern struct Unk03001AA0 gUnk_03001AA0;
extern struct OamData gUnk_03000EA0[];
extern const u8 gUnk_082F0A60[];
extern const u8 gUnk_082F0B30[];
extern const u8 gUnk_082E6940[];

#define DMA3_SET(src, dst, ctrl)                                \
    {                                                           \
        volatile u32 *dma = (volatile u32 *)0x040000D4;         \
        dma[0] = (u32)(src);                                    \
        dma[1] = (u32)(dst);                                    \
        dma[2] = (ctrl);                                        \
        dma[2];                                                 \
    }

void sub_08042B50(u16 *oamIndex, u16 *tileNum, u16 *vramOffset)
{
    u8 i;

    for (i = 0; i < gUnk_03001AA0.x69; i++) {
        if (gUnk_03001AA0.x61[i] != 0 && gUnk_03001AA0.x67 > 0xB) {
            switch (gUnk_03001AA0.x61[i]) {
            case 1:
                DMA3_SET(gUnk_082F0A60, &gUnk_03000EA0[*oamIndex], 0x84000002);
                gUnk_03000EA0[*oamIndex].tileNum = gUnk_03001AA0.x70;
                break;
            case 2:
                DMA3_SET(gUnk_082F0A60, &gUnk_03000EA0[*oamIndex], 0x84000002);
                gUnk_03000EA0[*oamIndex].tileNum = gUnk_03001AA0.x70 + 2;
                break;
            case 8:
                DMA3_SET(gUnk_082F0B30, &gUnk_03000EA0[*oamIndex], 0x84000002);
                gUnk_03000EA0[*oamIndex].tileNum = gUnk_03001AA0.x6C + 2;
                break;
            case 4:
                DMA3_SET(gUnk_082F0B30, &gUnk_03000EA0[*oamIndex], 0x84000002);
                gUnk_03000EA0[*oamIndex].tileNum = gUnk_03001AA0.x6C;
                break;
            }
            gUnk_03000EA0[*oamIndex].x = gUnk_03001AA0.x00[i];
            gUnk_03000EA0[*oamIndex].y = gUnk_03001AA0.x18[i];
            gUnk_03000EA0[*oamIndex].paletteNum = 9;
            (*oamIndex)++;
        }
        switch (gUnk_03001AA0.x61[i]) {
        case 1:
            DMA3_SET(gUnk_03001AA0.x7C, 0x06010000 + *vramOffset, 0x84000100);
            DMA3_SET(gUnk_082E6940, &gUnk_03000EA0[*oamIndex], 0x84000002);
            gUnk_03000EA0[*oamIndex].tileNum += *tileNum;
            gUnk_03000EA0[*oamIndex].x = gUnk_03001AA0.x00[i] + 8;
            gUnk_03000EA0[*oamIndex].y = gUnk_03001AA0.x18[i] - 8;
            gUnk_03000EA0[*oamIndex].paletteNum = 6;
            (*oamIndex)++;
            *vramOffset += 0x400;
            *tileNum += 0x20;
            break;
        case 2:
            DMA3_SET(gUnk_03001AA0.x7C, 0x06010000 + *vramOffset, 0x84000100);
            DMA3_SET(gUnk_082E6940, &gUnk_03000EA0[*oamIndex], 0x84000002);
            gUnk_03000EA0[*oamIndex].tileNum += *tileNum;
            gUnk_03000EA0[*oamIndex].x = gUnk_03001AA0.x00[i] - 0x20;
            gUnk_03000EA0[*oamIndex].y = gUnk_03001AA0.x18[i] - 8;
            gUnk_03000EA0[*oamIndex].paletteNum = 6;
            (*oamIndex)++;
            *vramOffset += 0x400;
            *tileNum += 0x20;
            break;
        case 8:
            DMA3_SET(gUnk_03001AA0.x7C, 0x06010000 + *vramOffset, 0x84000100);
            DMA3_SET(gUnk_082E6940, &gUnk_03000EA0[*oamIndex], 0x84000002);
            gUnk_03000EA0[*oamIndex].tileNum += *tileNum;
            gUnk_03000EA0[*oamIndex].x = gUnk_03001AA0.x00[i] - 8;
            gUnk_03000EA0[*oamIndex].y = gUnk_03001AA0.x18[i] + 8;
            gUnk_03000EA0[*oamIndex].paletteNum = 6;
            (*oamIndex)++;
            *vramOffset += 0x400;
            *tileNum += 0x20;
            break;
        case 4:
            DMA3_SET(gUnk_03001AA0.x7C, 0x06010000 + *vramOffset, 0x84000100);
            DMA3_SET(gUnk_082E6940, &gUnk_03000EA0[*oamIndex], 0x84000002);
            gUnk_03000EA0[*oamIndex].tileNum += *tileNum;
            gUnk_03000EA0[*oamIndex].x = gUnk_03001AA0.x00[i] - 8;
            gUnk_03000EA0[*oamIndex].y = gUnk_03001AA0.x18[i] - 0x20;
            gUnk_03000EA0[*oamIndex].paletteNum = 6;
            (*oamIndex)++;
            *vramOffset += 0x400;
            *tileNum += 0x20;
            break;
        }
    }
}
