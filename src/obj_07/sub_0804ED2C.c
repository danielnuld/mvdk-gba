#include "player.h"

struct Unk0812E128 {
    u8 x00;
    u8 pad[0x23];
};

extern u8 gUnk_03001B8C;
extern u8 gUnk_0300038B;
extern u8 gUnk_03001B90;
extern u8 gUnk_03000389;
extern u8 gUnk_03001BA0;
extern s32 gUnk_03000390;
extern s32 gUnk_03001BA4;
extern s32 gUnk_03001B88;
extern s16 gUnk_030012A0;
extern s16 gUnk_03001710;
extern struct OamData gUnk_03000EA0[];
extern const struct OamData gUnk_0812E170;
extern const u8 gUnk_0812E178[];
extern const struct Unk0812E128 gUnk_0812E128[];
extern const struct OamData gUnk_082EC748;
extern const u8 gUnk_082EC750[];

void sub_0807028C(u16 *oamIndex, u16 *tileNum, u16 *vramOffset);

#define DMA3_SET(src, dst, ctrl)                                \
    {                                                           \
        volatile u32 *dma = (volatile u32 *)0x040000D4;         \
        dma[0] = (u32)(src);                                    \
        dma[1] = (u32)(dst);                                    \
        dma[2] = (ctrl);                                        \
        dma[2];                                                 \
    }

void sub_0804ED2C(u16 *oamIndex, u16 *tileNum, u16 *vramOffset)
{
    if (gUnk_03001B8C) {
        DMA3_SET(&gUnk_0812E170, &gUnk_03000EA0[*oamIndex], 0x84000002);
        DMA3_SET(&gUnk_0812E178[gUnk_0812E128[gUnk_03000389].x00 << 8], 0x06010000 + *vramOffset, 0x84000040);
        gUnk_03000EA0[*oamIndex].tileNum += *tileNum;
        gUnk_03000EA0[*oamIndex].x = gUnk_03001BA4 - (gUnk_030012A0 >> 1) + 8;
        gUnk_03000EA0[*oamIndex].y = gUnk_03001B88 - (gUnk_03001710 >> 1) - 0x26;
        (*oamIndex)++;
        *tileNum += 8;
        *vramOffset += 0x100;
    }
    if (gUnk_0300038B) {
        DMA3_SET(&gUnk_082EC748, &gUnk_03000EA0[*oamIndex], 0x84000002);
        DMA3_SET(&gUnk_082EC750[gUnk_03001BA0 << 6], 0x06010000 + *vramOffset, 0x84000010);
        gUnk_03000EA0[*oamIndex].tileNum += *tileNum;
        gUnk_03000EA0[*oamIndex].paletteNum = 6;
        gUnk_03000EA0[*oamIndex].x = gUnk_03001BA4 - (gUnk_030012A0 >> 1) + 0xC;
        gUnk_03000EA0[*oamIndex].y = (gUnk_03000390 >> 8) - (gUnk_03001710 >> 1) + 8;
        gUnk_03000EA0[*oamIndex].priority = 0;
        (*oamIndex)++;
        *tileNum += 2;
        *vramOffset += 0x40;
    }
    if (gUnk_03001B90)
        sub_0807028C(oamIndex, tileNum, vramOffset);
}
