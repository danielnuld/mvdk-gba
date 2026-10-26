#include "player.h"

extern struct OamData gUnk_03000EA0[];
extern struct OamData gUnk_080CB7E8;
extern u8 gUnk_080CB7F0[];

u32 strlen(const char *);

#define DMA3_SET(src, dst, ctrl)                            \
    {                                                       \
        volatile u32 *dma = (volatile u32 *)0x040000D4;     \
        dma[0] = (u32)(src);                                \
        dma[1] = (u32)(dst);                                \
        dma[2] = (ctrl);                                    \
        dma[2];                                             \
    }

void sub_0802F9D8(const char *s, u8 x, u8 y, u16 *oamIndex, u16 *tile, u16 *vram, u8 pal)
{
    u8 len = strlen(s);
    u8 i;

    for (i = 0; i < len; i++) {
        if (s[i] == ' ') {
            x += 8;
            continue;
        }
        {
            DMA3_SET(gUnk_080CB7F0 + ((s[i] - 'A') << 5), 0x06010000 + *vram, 0x84000008);
            DMA3_SET(&gUnk_080CB7E8, &gUnk_03000EA0[*oamIndex], 0x84000002);
            gUnk_03000EA0[*oamIndex].x = x;
            gUnk_03000EA0[*oamIndex].y = y;
            gUnk_03000EA0[*oamIndex].tileNum += *tile;
            gUnk_03000EA0[*oamIndex].paletteNum = pal;
            gUnk_03000EA0[*oamIndex].priority = 1;
            (*oamIndex)++;
            (*tile)++;
            *vram += 0x20;
        }
        x += 8;
    }
}
