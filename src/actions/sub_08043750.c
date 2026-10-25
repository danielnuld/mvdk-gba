#include "player.h"

struct Unk03001B30 {
    u32 x00;  /* first tile of the HUD digits */
    u8 pad_04[0x10];
    u32 x14;  /* which HUD messages to show */
    u8 pad_18[0x4];
    u8 x1C_lo:4;
    u8 x1C_hi:4;
};

extern struct Unk03001B30 gUnk_03001B30;
extern struct OamData gUnk_03000EA0[];
extern struct OamData gUnk_080C8E28;
extern struct OamData gUnk_082F0DA0;
extern struct OamData gUnk_082F11CC;
extern u8 gUnk_082F0DA8[];
extern u8 gUnk_080C8E30[];
extern u8 gUnk_082F11D4[];
extern u8 gUnk_080CA130[];
extern const char gUnk_08076F6C[];  /* "LOST ALL" */
extern const char gUnk_08076F78[];  /* "MINI MARIOS" */
extern const char gUnk_08076F84[];  /* "GET TOY CARD" */

void sub_080434CC(const char *, u8, u8, u16 *, u16 *, u16 *, u8);
void sub_080435F4(const char *, u8, u8, u16 *, u8);

#define DMA3_SET(src, dst, ctrl)                            \
    {                                                       \
        volatile u32 *dma = (volatile u32 *)0x040000D4;     \
        dma[0] = (u32)(src);                                \
        dma[1] = (u32)(dst);                                \
        dma[2] = (ctrl);                                    \
        dma[2];                                             \
    }

void sub_08043750(u16 *oamIndex, u16 *tileNum, u16 *vramOffset)
{
    if (gUnk_03001B30.x14 & 0x10) {
        DMA3_SET(&gUnk_080C8E28, &gUnk_03000EA0[*oamIndex], 0x84000002);
        gUnk_03000EA0[*oamIndex].x = 0x38;
        gUnk_03000EA0[*oamIndex].y = 0x38;
        gUnk_03000EA0[*oamIndex].tileNum = gUnk_03001B30.x00 + gUnk_03001B30.x1C_hi * 4;
        gUnk_03000EA0[*oamIndex].paletteNum = 6;
        (*oamIndex)++;
        DMA3_SET(&gUnk_080C8E28, &gUnk_03000EA0[*oamIndex], 0x84000002);
        gUnk_03000EA0[*oamIndex].x = 0x58;
        gUnk_03000EA0[*oamIndex].y = 0x38;
        gUnk_03000EA0[*oamIndex].tileNum = gUnk_03001B30.x00 + ((gUnk_03001B30.x1C_lo + 1) >> 1) * 4;
        gUnk_03000EA0[*oamIndex].paletteNum = 6;
        (*oamIndex)++;
        *tileNum += 4;
        *vramOffset += 0x80;
        DMA3_SET(gUnk_080C8E30 + (((gUnk_03001B30.x1C_lo + 1) & 1) << 7), 0x06010000 + *vramOffset, 0x84000020);
        DMA3_SET(&gUnk_080C8E28, &gUnk_03000EA0[*oamIndex], 0x84000002);
        gUnk_03000EA0[*oamIndex].x = 0x62;
        gUnk_03000EA0[*oamIndex].y = 0x38;
        gUnk_03000EA0[*oamIndex].tileNum += *tileNum;
        gUnk_03000EA0[*oamIndex].paletteNum = 6;
        (*oamIndex)++;
    }
    if (gUnk_03001B30.x14 & 0x20) {
        *tileNum -= 0x20;
        *vramOffset -= 0x400;
        DMA3_SET(gUnk_082F0DA8, 0x06010000 + *vramOffset, 0x84000100);
        DMA3_SET(&gUnk_082F0DA0, &gUnk_03000EA0[*oamIndex], 0x84000002);
        gUnk_03000EA0[*oamIndex].x = 0x38;
        gUnk_03000EA0[*oamIndex].y = 0x48;
        gUnk_03000EA0[*oamIndex].tileNum += *tileNum;
        gUnk_03000EA0[*oamIndex].paletteNum = 8;
        (*oamIndex)++;
        *tileNum -= 0x20;
        *vramOffset -= 0x400;
        DMA3_SET(gUnk_082F11D4, 0x06010000 + *vramOffset, 0x84000100);
        DMA3_SET(&gUnk_082F11CC, &gUnk_03000EA0[*oamIndex], 0x84000002);
        gUnk_03000EA0[*oamIndex].x = 0x78;
        gUnk_03000EA0[*oamIndex].y = 0x48;
        gUnk_03000EA0[*oamIndex].tileNum += *tileNum;
        gUnk_03000EA0[*oamIndex].paletteNum = 8;
        (*oamIndex)++;
    }
    if (gUnk_03001B30.x14 & 0x80) {
        sub_080434CC(gUnk_08076F6C, 0x38, 0x40, oamIndex, tileNum, vramOffset, 8);
        sub_080434CC(gUnk_08076F78, 0x18, 0x50, oamIndex, tileNum, vramOffset, 8);
        *tileNum -= 4;
        *vramOffset -= 0x80;
        DMA3_SET(gUnk_080CA130, 0x06010000 + *vramOffset, 0x84000020);
        DMA3_SET(&gUnk_080C8E28, &gUnk_03000EA0[*oamIndex], 0x84000002);
        gUnk_03000EA0[*oamIndex].x = 0xC8;
        gUnk_03000EA0[*oamIndex].y = 0x50;
        gUnk_03000EA0[*oamIndex].tileNum += *tileNum;
        gUnk_03000EA0[*oamIndex].paletteNum = 8;
        (*oamIndex)++;
    }
    if (gUnk_03001B30.x14 & 0x40)
        sub_080435F4(gUnk_08076F84, 0x20, 0x28, oamIndex, 6);
}
