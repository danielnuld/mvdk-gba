#include "player.h"

struct HS {
    u8 pad[0xC];
    u8 xC;
    u8 xD;
    u8 padE[6];
    u32 x14;
    u32 x18;
};
extern struct HS gUnk_03000A10;
extern struct OamData gUnk_03000EA0[];
extern s8 gUnk_03000BB4;
extern u32 gUnk_03001B30[];
extern const u8 gUnk_082EBC2C[];
extern const u8 gUnk_082EAE78[];
extern const u8 gUnk_082EC748[];

#define DMA3_SET(src, dst, ctrl)                    {                                                   dma[0] = (u32)(src);                            dma[1] = (u32)(dst);                            dma[2] = (ctrl);                                dma[2];                                     }

void sub_0800A2B8(u32 a, u32 b, u16 *idx)
{
    u32 x = a;
    u32 y = b;
    volatile u32 *dma = (volatile u32 *)0x040000D4;

    DMA3_SET(gUnk_082EBC2C, &gUnk_03000EA0[*idx], 0x84000002);
    gUnk_03000EA0[*idx].x = x;
    gUnk_03000EA0[*idx].y = y;
    gUnk_03000EA0[*idx].tileNum = gUnk_03000A10.x14;
    (*idx)++;
    x += 0x18;
    y += 4;
    if (gUnk_03000BB4 != 0) {
        DMA3_SET(gUnk_082EAE78, &gUnk_03000EA0[*idx], 0x84000002);
        gUnk_03000EA0[*idx].x = x;
        gUnk_03000EA0[*idx].y = y;
        gUnk_03000EA0[*idx].paletteNum = 6;
        gUnk_03000EA0[*idx].tileNum = gUnk_03000A10.x18;
        } else {
        if (gUnk_03000A10.xD != 0) {
            DMA3_SET(gUnk_082EC748, &gUnk_03000EA0[*idx], 0x84000002);
            gUnk_03000EA0[*idx].x = x;
            gUnk_03000EA0[*idx].y = y;
            gUnk_03000EA0[*idx].paletteNum = 6;
            gUnk_03000EA0[*idx].tileNum = gUnk_03000A10.xD * 2 + gUnk_03001B30[1];
            (*idx)++;
            x += 8;
        }
        DMA3_SET(gUnk_082EC748, &gUnk_03000EA0[*idx], 0x84000002);
        gUnk_03000EA0[*idx].x = x;
        gUnk_03000EA0[*idx].y = y;
        gUnk_03000EA0[*idx].paletteNum = 6;
        gUnk_03000EA0[*idx].tileNum = gUnk_03000A10.xC * 2 + gUnk_03001B30[1];
    }
    (*idx)++;
}
