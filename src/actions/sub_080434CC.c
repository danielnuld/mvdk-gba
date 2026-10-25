#include "player.h"

extern struct OamData gUnk_03000EA0[];
extern const u8 gUnk_080C8E28[];
extern const u8 gUnk_080C8E30[];

u32 strlen(const char *s);

#define DMA3_SET(src, dst, ctrl)                                \
    {                                                           \
        volatile u32 *dma = (volatile u32 *)0x040000D4;         \
        dma[0] = (u32)(src);                                    \
        dma[1] = (u32)(dst);                                    \
        dma[2] = (ctrl);                                        \
        dma[2];                                                 \
    }

void sub_080434CC(const char *str, u8 x, u8 y, u16 *oamIndex, u16 *tileNum, u16 *vramOffset, u8 palette)
{
    u8 len = strlen(str);
    u8 i;

    for (i = 0; i < len; i++) {
        if (str[i] == ' ') {
            x += 0x10;
        } else {
            *tileNum -= 4;
            *vramOffset -= 0x80;
            DMA3_SET(gUnk_080C8E30 + (str[i] - 'A') * 0x80, 0x06010000 + *vramOffset, 0x84000020);
            DMA3_SET(gUnk_080C8E28, &gUnk_03000EA0[*oamIndex], 0x84000002);
            gUnk_03000EA0[*oamIndex].x = x;
            gUnk_03000EA0[*oamIndex].y = y;
            gUnk_03000EA0[*oamIndex].tileNum += *tileNum;
            gUnk_03000EA0[*oamIndex].paletteNum = palette;
            (*oamIndex)++;
            x += 0x10;
        }
    }
}
