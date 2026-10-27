/* The ROM keeps the parameters in r7/r6, so they live across a basic-block boundary that emits no code: an
 * address-taken label (`asm("" :: "X"(&&L)); L:`) before load2 gives it (listed in tools/agents/tricks.txt). */
#include "player.h"

struct Unk03001AA0 {
    u8 pad_00[0x67];
    u8 x67;
    u8 x68;
    u8 x69;
    u8 pad_6A[0x2];
    u32 x6C;
    u32 x70;
    u8 x74;
    u8 pad_75;
    u16 x76;
};

extern struct Unk03001AA0 gUnk_03001AA0;
extern u8 gUnk_082F0A68[];
extern u8 gUnk_06010000[];
extern u8 gUnk_082F0B38[];

#define DMA3_SET(src, dst, ctrl)                            \
    {                                                       \
        volatile u32 *dma = (volatile u32 *)0x040000D4;     \
        dma[0] = (u32)(src);                                \
        dma[1] = (u32)(dst);                                \
        dma[2] = (ctrl);                                    \
        dma[2];                                             \
    }

static inline void load2(u16 *tileNum, u16 *vramOffset, u8 *a, u8 *b)
{
    u32 t;

    do { do { gUnk_03001AA0.x70 = *tileNum; } while (0); } while (0);
    DMA3_SET(a, gUnk_06010000 + *vramOffset, 0x84000020);
    t = *tileNum + 4;
    gUnk_03001AA0.x6C = (u16)t;
    *vramOffset += 0x80;
    DMA3_SET(b, gUnk_06010000 + *vramOffset, 0x84000020);
    *tileNum = t + 4;
    *vramOffset += 0x80;
}

void sub_08042580(u16 *tileNum, u16 *vramOffset)
{
    gUnk_03001AA0.x68 = 0;
    gUnk_03001AA0.x67 = 0;
    gUnk_03001AA0.x69 = 0;
    gUnk_03001AA0.x74 = 0;
    gUnk_03001AA0.x76 = 0x78;
    asm("" :: "X"(&&L)); L: ;
    load2(tileNum, vramOffset, gUnk_082F0A68, gUnk_082F0B38);
}
