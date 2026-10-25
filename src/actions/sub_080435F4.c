#include "player.h"

extern struct OamData gUnk_03000EA0[];
extern struct OamData gUnk_080CABA8;  /* template entry for a text glyph */
extern struct { u8 pad_00[0x8]; u32 x08; } gUnk_03001B30;  /* +8: first tile of the font */

u32 strlen(const char *);

#define DMA3_SET(src, dst, ctrl)                            \
    {                                                       \
        volatile u32 *dma = (volatile u32 *)0x040000D4;     \
        dma[0] = (u32)(src);                                \
        dma[1] = (u32)(dst);                                \
        dma[2] = (ctrl);                                    \
        dma[2];                                             \
    }

/* draws a string as 8x8 sprites at (x, y): letters, '!' (tile +0x1A), spaces skipped */
void sub_080435F4(const char *s, u8 x, u8 y, u16 *oamIndex, u8 palette)
{
    u8 len = strlen(s);
    u8 i;

    for (i = 0; i < len; i++) {
        if (s[i] == ' ') {
            x += 8;
            continue;
        }
        DMA3_SET(&gUnk_080CABA8, &gUnk_03000EA0[*oamIndex], 0x84000002);
        gUnk_03000EA0[*oamIndex].x = x;
        gUnk_03000EA0[*oamIndex].y = y;
        if (s[i] == '!')
            gUnk_03000EA0[*oamIndex].tileNum = gUnk_03001B30.x08 + 0x1A;
        else if ((u8)(s[i] - 'a') <= 'z' - 'a')
            gUnk_03000EA0[*oamIndex].tileNum = gUnk_03001B30.x08 + (s[i] - 'a');
        else
            gUnk_03000EA0[*oamIndex].tileNum = gUnk_03001B30.x08 + (s[i] - 'A');
        gUnk_03000EA0[*oamIndex].paletteNum = palette;
        (*oamIndex)++;
        x += 8;
    }
}
