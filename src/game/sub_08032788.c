#include "global.h"

#define DMA3_SET(src, dst, ctrl) { u32 s_ = (u32)(src); volatile u32 *dma = (volatile u32 *)0x040000D4; dma[0] = s_; dma[1] = (u32)(dst); dma[2] = (ctrl); dma[2]; }

extern u8 *gUnk_080788FC;
extern u16 gUnk_08081D98[][2][0x200];

void sub_0802C104(u32, u32);

void sub_08032788(u32 a, u32 flags)
{
    u32 t = (*gUnk_080788FC & 0x18) != 0;

    if (flags & 1) {
        DMA3_SET(gUnk_08081D98[a][t], 0x05000000, 0x80000100);
        sub_0802C104(0, 0);
    }
    if (flags & 2) {
        DMA3_SET(gUnk_08081D98[a][t] + 0x100, 0x05000200, 0x84000080);
        sub_0802C104(0, 1);
    }
}
