/* NONMATCHING: register allocation only (98 diff lines, was 116). The DMA part as a static inline (load2) gets the
 * early source loads. The ROM's params in r7/r6 need them to be global pseudos: a real block boundary at the top
 * (`if (gUnk_03001AA0.x69 == 99) return;` before the zero stores) gives the ROM's r7/r6, r0/r1 temps and ip, so the
 * original must have a block boundary that emits no code. Round 9: do { } while (0) around any part, extern
 * gUnk_06010000, param copies to locals (at the top or after the zero stores), and an `if (p) asm(""); else asm("");`
 * (does not fold away: cmp/beq/b stay) all fail. */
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

static inline void load2(u16 *tileNum, u16 *vramOffset, u8 *a, u8 *b)
{
    u32 t;

    gUnk_03001AA0.x70 = *tileNum;
    DMA3_SET(a, 0x06010000 + *vramOffset, 0x84000020);
    t = *tileNum + 4;
    gUnk_03001AA0.x6C = (u16)t;
    *vramOffset += 0x80;
    DMA3_SET(b, 0x06010000 + *vramOffset, 0x84000020);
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
    load2(tileNum, vramOffset, gUnk_082F0A68, gUnk_082F0B38);
}
