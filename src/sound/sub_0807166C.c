#include "snd.h"

extern void *gUnk_03001EE0;
extern void *gUnk_03001EE8;
extern void *gUnk_03001EF8;
extern void *gUnk_03001EFC;
extern u16 gUnk_04000200;

void sub_0800023C(void);
void sub_08000260(void);
void sub_080002A0(void);
void sub_08001840(void);
void sub_08001968(void);
void sub_08072230(void);
struct SndM *sub_0807226C(u32);
void sub_08073B18(void);

#define DMA3_COPY32(src, dst, cnt) {          \
    volatile u32 *dma = (volatile u32 *)0x040000D4; \
    dma[0] = (u32)(src);                         \
    dma[1] = (u32)(dst);                         \
    dma[2] = (cnt);                              \
    dma[2];                                      \
}

void sub_0807166C(u32 unused0, u32 unused1, u32 n, u32 d, u32 e)
{
    u32 zero;
    struct SndM **pm;
    struct SndM *m;
    u8 *dst;
    u8 *dst2;

    if (n == 0)
        n = 1;
    sub_08072230();
    pm = &gUnk_03001F10;
    *pm = sub_0807226C(sizeof(struct SndM) + (n - 1) * sizeof(struct SndV));
    {
        u8 *pe = (u8 *)gUnk_03001F10 + 0x14C3;
        zero = 0;
        *pe = e;
    }
    gUnk_03001EE0 = dst = (u8 *)(m = gUnk_03001F10) + 0xB50;
    DMA3_COPY32(sub_0800023C, dst, 0x80000074);
    gUnk_03001EF8 = dst + ((u32)sub_08000260 - (u32)sub_0800023C);
    gUnk_03001EE8 = dst + ((u32)sub_080002A0 - (u32)sub_0800023C);
    gUnk_03001EE4 = (void *)(dst2 = (u8 *)m + 0xC38);
    DMA3_COPY32(sub_08001840, dst2, 0x800001C8);
    gUnk_03001EFC = dst2 + ((u32)sub_08001968 - (u32)sub_08001840);
    m->count = n;
    gUnk_03001F10->x04 = e;
    gUnk_03001F10->x03 = d;
    gUnk_03001F10->flags = 0x12;
    gUnk_03001F10->x08 = gUnk_03001F10->x06 = gUnk_03001F10->x07 = 2;
    gUnk_03001F10->x05 = zero;
    gUnk_03001F10->x02 = 0x12;
    *(volatile u16 *)0x04000084 = 0x80;
    *(volatile u16 *)0x04000080 = zero;
    *(volatile u16 *)0x04000082 = 0xDE0C;
    *(volatile u32 *)0x040000C0 = 0x040000A0;
    *(volatile u32 *)0x040000CC = 0x040000A4;
    *(volatile u32 *)0x040000BC = (u32)((u8 *)gUnk_03001F10 + (gUnk_03001F10->x06 * 0x240 + 0x10));
    *(volatile u32 *)0x040000C8 = (u32)((u8 *)gUnk_03001F10 + (gUnk_03001F10->x06 * 0x240 + 0x10) + 0x120);
    REG_DMA1CNT = 0xF6600004;
    REG_DMA2CNT = 0xF6600004;
    *(volatile u32 *)0x04000104 = 0x0080FC00;
    gUnk_04000200 |= 0x600;
    sub_08073B18();
}
