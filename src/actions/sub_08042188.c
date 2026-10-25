#include "player.h"

/* the countdown of sub_08041F70 */
struct Countdown {
    s32 x00;  /* arrow x */
    s32 x04;  /* arrow y */
    s32 x08;  /* digits x */
    s32 x0C;  /* digits y */
    s32 x10;
    s8 x14;
    s8 x15;
    u8 pad_16;
    u8 x17;   /* off-screen side: 1 left, 2 right, 4 below, 8 above */
    u8 x18;   /* visible */
    u8 pad_19[0x7];
    u32 x20;  /* tile of the up/down arrow */
    u32 x24;  /* tile of the left/right arrow */
    u8 x28;   /* ones */
    u8 x29;   /* tens */
    u8 x2A;   /* frame counter, 0..0x1F */
};

extern struct Countdown gUnk_03001A70;
extern struct OamData gUnk_03000EA0[];
extern struct { u32 x00; u32 x04; } gUnk_03001B30;  /* x04: tile of the digit 0 (2 tiles per digit) */
extern struct OamData gUnk_082E6760;  /* OAM templates: the left/right arrow, the up/down arrow, a digit */
extern struct OamData gUnk_082E8190;
extern struct OamData gUnk_082EC748;

#define DMA3_SET(src, dst, ctrl)                                \
    {                                                           \
        volatile u32 *dma = (volatile u32 *)0x040000D4;         \
        dma[0] = (u32)(src);                                    \
        dma[1] = (u32)(dst);                                    \
        dma[2] = (ctrl);                                        \
        dma[2];                                                 \
    }

/* puts the countdown's OAM entries: an arrow toward gUnk_03001960 when it is off screen (blinking), then the
 * digits */
void sub_08042188(u16 *oamIndex)
{
    if (gUnk_03001A70.x18 != 1)
        return;
    if (gUnk_03001A70.x17 != 0 && gUnk_03001A70.x2A > 0xB) {
        switch (gUnk_03001A70.x17) {
        case 1:
            DMA3_SET(&gUnk_082E6760, &gUnk_03000EA0[*oamIndex], 0x84000002);
            gUnk_03000EA0[*oamIndex].tileNum = gUnk_03001A70.x24;
            break;
        case 2:
            DMA3_SET(&gUnk_082E6760, &gUnk_03000EA0[*oamIndex], 0x84000002);
            gUnk_03000EA0[*oamIndex].tileNum = gUnk_03001A70.x24 + 4;
            break;
        case 8:
            DMA3_SET(&gUnk_082E8190, &gUnk_03000EA0[*oamIndex], 0x84000002);
            gUnk_03000EA0[*oamIndex].tileNum = gUnk_03001A70.x20 + 4;
            break;
        case 4:
            DMA3_SET(&gUnk_082E8190, &gUnk_03000EA0[*oamIndex], 0x84000002);
            gUnk_03000EA0[*oamIndex].tileNum = gUnk_03001A70.x20;
            break;
        }
        gUnk_03000EA0[*oamIndex].x = gUnk_03001A70.x00;
        gUnk_03000EA0[*oamIndex].y = gUnk_03001A70.x04;
        gUnk_03000EA0[*oamIndex].paletteNum = 9;
        (*oamIndex)++;
    }
    if (gUnk_03001A70.x29 != 0) {
        DMA3_SET(&gUnk_082EC748, &gUnk_03000EA0[*oamIndex], 0x84000002);
        gUnk_03000EA0[*oamIndex].tileNum = gUnk_03001B30.x04 + gUnk_03001A70.x29 * 2;
        gUnk_03000EA0[*oamIndex].x = gUnk_03001A70.x08 - 8;
        gUnk_03000EA0[*oamIndex].y = gUnk_03001A70.x0C;
        gUnk_03000EA0[*oamIndex].paletteNum = 6;
        (*oamIndex)++;
        DMA3_SET(&gUnk_082EC748, &gUnk_03000EA0[*oamIndex], 0x84000002);
        gUnk_03000EA0[*oamIndex].tileNum = gUnk_03001B30.x04 + gUnk_03001A70.x28 * 2;
        gUnk_03000EA0[*oamIndex].x = gUnk_03001A70.x08;
        gUnk_03000EA0[*oamIndex].y = gUnk_03001A70.x0C;
        gUnk_03000EA0[*oamIndex].paletteNum = 6;
    } else {
        DMA3_SET(&gUnk_082EC748, &gUnk_03000EA0[*oamIndex], 0x84000002);
        gUnk_03000EA0[*oamIndex].tileNum = gUnk_03001B30.x04 + gUnk_03001A70.x28 * 2;
        gUnk_03000EA0[*oamIndex].x = gUnk_03001A70.x08 - 4;
        gUnk_03000EA0[*oamIndex].y = gUnk_03001A70.x0C;
        gUnk_03000EA0[*oamIndex].paletteNum = 6;
    }
    (*oamIndex)++;
}
