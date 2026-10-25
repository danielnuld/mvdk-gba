#include "player.h"

extern u32 gUnk_03001B30[7];
extern u8 gUnk_080C9B30[];
extern u8 gUnk_082EC750[];
extern u8 gUnk_082E830C[];
extern u8 gUnk_080CABB0[];

#define DMA3_SET(src, dst, ctrl)                            \
    {                                                       \
        volatile u32 *dma = (volatile u32 *)0x040000D4;     \
        dma[0] = (u32)(src);                                \
        dma[1] = (u32)(dst);                                \
        dma[2] = (ctrl);                                    \
        dma[2];                                             \
    }

/* loads six sprite graphics blocks to OBJ VRAM at *vramOffset, keeping each one's first tile in gUnk_03001B30 */
void sub_08042FB0(u16 *tileNum, u16 *vramOffset)
{
    gUnk_03001B30[0] = *tileNum;
    DMA3_SET(gUnk_080C9B30, 0x06010000 + *vramOffset, 0x84000140);
    *vramOffset += 0x500;
    gUnk_03001B30[1] = (u16)(*tileNum + 0x28);
    DMA3_SET(gUnk_082EC750, 0x06010000 + *vramOffset, 0x840000A0);
    *vramOffset += 0x280;
    gUnk_03001B30[3] = (u16)(*tileNum + 0x3C);
    DMA3_SET(gUnk_082E830C, 0x06010000 + *vramOffset, 0x84000060);
    *vramOffset += 0x180;
    gUnk_03001B30[4] = (u16)(*tileNum + 0x48);
    DMA3_SET(gUnk_080C9B30 + 0x980, 0x06010000 + *vramOffset, 0x84000020);
    *vramOffset += 0x80;
    gUnk_03001B30[2] = (u16)(*tileNum + 0x4C);
    DMA3_SET(gUnk_080CABB0, 0x06010000 + *vramOffset, 0x840000D0);
    *vramOffset += 0x340;
    DMA3_SET(gUnk_080CABB0 + 0x4C0, 0x06010000 + *vramOffset, 0x84000008);
    *vramOffset += 0x20;
    *tileNum += 0x67;
    gUnk_03001B30[5] = 0;
    gUnk_03001B30[6] = 0;
}
