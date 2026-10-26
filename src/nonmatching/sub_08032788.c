/* NONMATCHING: constant folding of the DMA source address (ROM adds a<<11 to (t<<10)+K; ours reassociates) */
#include "global.h"

#define DMA3_SET(src, dst, ctrl) { volatile u32 *dma = (volatile u32 *)0x040000D4; dma[0] = (u32)(src); dma[1] = (u32)(dst); dma[2] = (ctrl); dma[2]; }

extern u8 *gUnk_080788FC;

void sub_0802C104(u32, u32);

void sub_08032788(u32 a, u32 flags)
{
    u32 t = (*gUnk_080788FC & 0x18) != 0;

    if (flags & 1) {
        DMA3_SET(a * 0x800 + (t * 0x400 + 0x08081D98), 0x05000000, 0x80000100);
        sub_0802C104(0, 0);
    }
    if (flags & 2) {
        DMA3_SET(a * 0x800 + (t * 0x400 + 0x08081D98) + 0x200, 0x05000200, 0x84000080);
        sub_0802C104(0, 1);
    }
}
