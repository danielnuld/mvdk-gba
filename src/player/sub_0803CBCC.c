#include "player.h"

struct CBCCAnim {
    u8 tile;
    u8 duration;
    u8 pad[0x22];
};

extern u8 gUnk_03001970;
extern u8 gUnk_03000D84;
extern u8 gUnk_03001A44;
extern u8 gUnk_03001928;
extern u8 gUnk_03001A00;
extern struct CBCCAnim gUnk_08657630[];
extern u8 gUnk_086576C0[];
extern u8 gUnk_086576C8[];
extern struct OamData gUnk_03000EA0[];
extern struct Player *gUnk_03000D7C;
extern s16 gUnk_03001724;
extern s16 gUnk_030012F4;

#define DMA3_SET(src, dst, ctrl)                     \
    {                                                \
        volatile u32 *dma = (volatile u32 *)0x040000D4;              \
        dma[0] = (u32)(src);                         \
        dma[1] = (u32)(dst);                         \
        dma[2] = (ctrl);                             \
        dma[2];                                      \
    }

void sub_0803CBCC(u16 *oamIndex, u16 *tileNum, u16 *vramOffset)
{
    struct CBCCAnim *anim;

    if (gUnk_03001970 == 0) {
        if (gUnk_03000D84 > 1) {
            gUnk_03001970 = 1;
            gUnk_03001A44 = 0;
            gUnk_03001928 = gUnk_08657630[0].duration;
        }
    } else if (gUnk_03000D84 <= 1) {
        gUnk_03001970 = 0;
    } else {
        anim = &gUnk_08657630[gUnk_03001A44];
        if (gUnk_03001A00 != 0 && --gUnk_03001928 == 0) {
            if (++gUnk_03001A44 > 3)
                gUnk_03001A44 = 0;
            gUnk_03001928 = gUnk_08657630[gUnk_03001A44].duration;
        }
        DMA3_SET(gUnk_086576C0, &gUnk_03000EA0[*oamIndex], 0x84000002);
        DMA3_SET(gUnk_086576C8 + anim->tile * 0x100, 0x06010000 + *vramOffset, 0x84000040);
        gUnk_03000EA0[*oamIndex].x = (gUnk_03000D7C->x >> 8) - gUnk_03001724;
        gUnk_03000EA0[*oamIndex].y = (gUnk_03000D7C->y >> 8) - gUnk_030012F4;
        gUnk_03000EA0[*oamIndex].paletteNum = 7;
        gUnk_03000EA0[*oamIndex].tileNum += *tileNum;
        gUnk_03000EA0[*oamIndex].priority = 1;
        (*oamIndex)++;
        *tileNum += 8;
        *vramOffset += 0x100;
    }
}
