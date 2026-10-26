/* NONMATCHING: register allocation only. The ROM copies both parameters to r7/r6 at entry, does the zero stores with
 * r0/r1, keeps &gUnk_03001AA0 in ip and loads both DMA sources (r2, r8) before the x70 store; ours keeps the parameters
 * in r0/r1 and loads each source at its DMA. Moving the DMA part into a static inline taking (tileNum, vramOffset,
 * src1, src2) gets the early source loads (98 differing lines instead of 116) but not the parameter copies.
 * The params in r7/r6 suggest global pseudos (live in 2+ basic blocks) in the original, so its C
 * likely had a block boundary this one lacks; local a/b source copies (any order, top or mid) and an inline holding
 * the whole body all stay at 98-120 lines. */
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
extern u8 gUnk_082F0B38[];

#define DMA3_SET(src, dst, ctrl)                            \
    {                                                       \
        volatile u32 *dma = (volatile u32 *)0x040000D4;     \
        dma[0] = (u32)(src);                                \
        dma[1] = (u32)(dst);                                \
        dma[2] = (ctrl);                                    \
        dma[2];                                             \
    }

void sub_08042580(u16 *tileNum, u16 *vramOffset)
{
    u32 t;

    gUnk_03001AA0.x68 = 0;
    gUnk_03001AA0.x67 = 0;
    gUnk_03001AA0.x69 = 0;
    gUnk_03001AA0.x74 = 0;
    gUnk_03001AA0.x76 = 0x78;
    gUnk_03001AA0.x70 = *tileNum;
    DMA3_SET(gUnk_082F0A68, 0x06010000 + *vramOffset, 0x84000020);
    t = *tileNum + 4;
    gUnk_03001AA0.x6C = (u16)t;
    *vramOffset += 0x80;
    DMA3_SET(gUnk_082F0B38, 0x06010000 + *vramOffset, 0x84000020);
    *tileNum = t + 4;
    *vramOffset += 0x80;
}
