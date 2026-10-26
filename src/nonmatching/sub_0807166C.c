/* NONMATCHING: same stores, but register allocation differs (ROM keeps e on the stack, no hoisted DMA base; &gUnk_03001F10 in r5) */
#include "../sound/snd.h"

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

void sub_0807166C(u32 unused0, u32 unused1, u32 n, u32 d, u8 e)
{
    u32 zero;
    struct SndM *m;
    u8 *dst;

    if (n == 0)
        n = 1;
    sub_08072230();
    gUnk_03001F10 = sub_0807226C(sizeof(struct SndM) + (n - 1) * sizeof(struct SndV));
    zero = 0;
    *((u8 *)gUnk_03001F10 + 0x14C3) = e;
    m = gUnk_03001F10;
    dst = (u8 *)m + 0xB50;
    gUnk_03001EE0 = dst;
    *(volatile u32 *)0x040000D4 = (u32)sub_0800023C;
    *(volatile u32 *)0x040000D8 = (u32)dst;
    *(volatile u32 *)0x040000DC = 0x80000074;
    *(volatile u32 *)0x040000DC;
    gUnk_03001EF8 = dst + ((u32)sub_08000260 - (u32)sub_0800023C);
    gUnk_03001EE8 = dst + ((u32)sub_080002A0 - (u32)sub_0800023C);
    dst = (u8 *)m + 0xC38;
    gUnk_03001EE4 = (void *)dst;
    *(volatile u32 *)0x040000D4 = (u32)sub_08001840;
    *(volatile u32 *)0x040000D8 = (u32)dst;
    *(volatile u32 *)0x040000DC = 0x800001C8;
    *(volatile u32 *)0x040000DC;
    gUnk_03001EFC = dst + ((u32)sub_08001968 - (u32)sub_08001840);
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
    *(volatile u32 *)0x040000BC = (u32)((u8 *)gUnk_03001F10 + gUnk_03001F10->x06 * 0x240 + 0x10);
    *(volatile u32 *)0x040000C8 = (u32)((u8 *)gUnk_03001F10 + gUnk_03001F10->x06 * 0x240 + 0x10 + 0x120);
    REG_DMA1CNT = 0xF6600004;
    REG_DMA2CNT = 0xF6600004;
    *(volatile u32 *)0x04000104 = 0x0080FC00;
    gUnk_04000200 |= 0xC00;
    sub_08073B18();
}
