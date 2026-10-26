#include "player.h"

struct Anim {
    u16 frame;
    u16 timer;
    u32 state;
};

extern struct Anim gUnk_03001D20[];
extern struct Player *gUnk_03001D10[];
extern struct OamData gUnk_03000EA0[];
extern const u8 gUnk_0861E0B8[];
extern const u8 gUnk_0861E0B0[];
extern const u8 gUnk_08621308[];
extern const u8 gUnk_08621300[];
extern const u8 gUnk_086201E0[];
extern const u8 gUnk_086201D8[];

#define DMA3_SET(src, dst, ctrl)                                \
    {                                                           \
        volatile u32 *dma = (volatile u32 *)0x040000D4;         \
        dma[0] = (u32)(src);                                    \
        dma[1] = (u32)(dst);                                    \
        dma[2] = (ctrl);                                        \
        dma[2];                                                 \
    }

#define OAM_POS()                                                                   \
    gUnk_03000EA0[*oamIndex].x = (gUnk_03001D10[i]->x >> 8) - 8;                    \
    gUnk_03000EA0[*oamIndex].y = (gUnk_03001D10[i]->y >> 8) - 12;                   \
    gUnk_03000EA0[*oamIndex].tileNum += *tileNum;                                   \
    gUnk_03000EA0[*oamIndex].paletteNum = i + 8;

void sub_0805E0D0(u16 *oamIndex, u16 *tileNum, u16 *vramOffset)
{
    u8 i;

    for (i = 0; i < 3; i++) {
        switch (gUnk_03001D20[i].state) {
        case 0:
            DMA3_SET((u32)gUnk_0861E0B8 + (gUnk_03001D20[i].frame << 9), 0x06010000 + *vramOffset, 0x84000080);
            DMA3_SET(gUnk_0861E0B0, &gUnk_03000EA0[*oamIndex], 0x84000002);
            OAM_POS()
            gUnk_03000EA0[*oamIndex].priority = 3;
            gUnk_03000EA0[*oamIndex].objMode = 1;
            (*oamIndex)++;
            *vramOffset += 0x200;
            *tileNum += 0x10;
            break;
        case 2:
            DMA3_SET((u32)gUnk_08621308 + (gUnk_03001D20[i].frame << 9), 0x06010000 + *vramOffset, 0x84000080);
            DMA3_SET(gUnk_08621300, &gUnk_03000EA0[*oamIndex], 0x84000002);
            OAM_POS()
            gUnk_03000EA0[*oamIndex].objMode = 1;
            gUnk_03000EA0[*oamIndex].priority = 3;
            (*oamIndex)++;
            *vramOffset += 0x200;
            *tileNum += 0x10;
            break;
        case 3:
            DMA3_SET((u32)gUnk_086201E0 + (gUnk_03001D20[i].frame << 9), 0x06010000 + *vramOffset, 0x84000080);
            DMA3_SET(gUnk_086201D8, &gUnk_03000EA0[*oamIndex], 0x84000002);
            OAM_POS()
            gUnk_03000EA0[*oamIndex].objMode = 1;
            gUnk_03000EA0[*oamIndex].priority = 3;
            (*oamIndex)++;
            *vramOffset += 0x200;
            *tileNum += 0x10;
            break;
        }
    }
}
