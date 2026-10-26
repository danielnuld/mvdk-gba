#include "global.h"

struct Tbl {
    u8 x00;
    u8 pad_01[0x23];
};

extern u16 gUnk_0300192C;
extern u16 gUnk_03001930;
extern u16 gUnk_030002D4;
extern u16 gUnk_030002D6;
extern u16 gUnk_030002D8;
extern u16 gUnk_030002DA;
extern u16 gUnk_030002DC;
extern u16 gUnk_030002DE;
extern u16 gUnk_030002E0;
extern u16 gUnk_030002E2;
extern u16 gUnk_030002E4;
extern s8 gUnk_030002E9;
extern s8 gUnk_030002EA;
extern u8 gUnk_06010000[];
extern const u8 gUnk_085E0D90[];
extern const u8 gUnk_085E1188[];
extern const u8 gUnk_085E0908[];
extern struct Tbl gUnk_085E0AC4[];
extern const u8 gUnk_085E0B14[];
extern struct Tbl gUnk_085E0EBC[];
extern const u8 gUnk_085E0F0C[];
extern struct Tbl gUnk_085E063C[];
extern const u8 gUnk_085E068C[];
extern const u8 gUnk_08296810[];
extern const u8 gUnk_08295FE4[];
extern const u8 gUnk_082957B8[];

#define DMA3_SET(src, dst, ctrl)                    {                                                   dma[0] = (u32)(src);                            dma[1] = (u32)(dst);                            dma[2] = (ctrl);                                dma[2];                                     }

#define LOAD(src, var, ctrl, tinc, vinc)                    DMA3_SET(src, gUnk_0300192C + 0x06010000, ctrl);   var = gUnk_03001930;                                gUnk_03001930 += tinc;                              gUnk_0300192C += vinc;

/* loads the tile sheets of the screen to VRAM, one after another, and records where each one went */
void sub_08036D3C(void)
{
    volatile u32 *dma = (volatile u32 *)0x040000D4;

    LOAD(gUnk_085E0D90, gUnk_030002D4, 0x84000020, 4, 0x80)
    LOAD(gUnk_085E1188, gUnk_030002D6, 0x84000020, 4, 0x80)
    LOAD(gUnk_085E0908, gUnk_030002D8, 0x84000020, 4, 0x80)
    LOAD(gUnk_085E0B14 + (gUnk_085E0AC4[gUnk_030002E9].x00 << 7), gUnk_030002DA, 0x84000020, 4, 0x80)
    LOAD(gUnk_085E0F0C + (gUnk_085E0EBC[gUnk_030002EA].x00 << 7), gUnk_030002DC, 0x84000020, 4, 0x80)
    LOAD(gUnk_085E068C + (gUnk_085E063C[gUnk_030002E9].x00 << 7), gUnk_030002DE, 0x84000020, 4, 0x80)
    LOAD(gUnk_08296810, gUnk_030002E0, 0x84000200, 0x40, 0x800)
    LOAD(gUnk_08295FE4, gUnk_030002E4, 0x84000200, 0x40, 0x800)
    LOAD(gUnk_082957B8, gUnk_030002E2, 0x84000200, 0x40, 0x800)
}
