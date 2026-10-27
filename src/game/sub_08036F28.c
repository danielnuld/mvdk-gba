#include "global.h"

extern s8 gUnk_03000B80;
extern u8 gUnk_03000B58;
extern u16 gUnk_030002D0;
extern u16 gUnk_03001930;
extern u16 gUnk_0300192C;
extern u8 gUnk_03000EA0[];

u8 sub_0800FE2C(u8, u8, u8, u8 *);
u8 sub_08014C6C(void);
u8 sub_08014AB8(void);
void sub_08036D3C(void);
void sub_080363D8(s8, s8, u8);
void sub_08036564(s8, s8);
void sub_080366D0(void);
void sub_080367C0(void);
void sub_08035CCC(u8, u8, u8, u16);
void sub_08036858(u8);
void sub_0801B4BC(void);

/* one entry: its 4-byte out buffer is local to the inline (keeps `add rX, sp, #4` at each use, no gcse hoist) */
static inline void one(u8 a, u8 j, u8 n, u8 id, u8 i)
{
    u8 buf[4];

    sub_0800FE2C(a, j, 0, buf);
    if (n > i)
        sub_080363D8(id, i, buf[0]);
}

void sub_08036F28(void)
{
    volatile u32 fill;
    u8 id;
    u8 n;
    u8 i;
    volatile u32 *dma;

    if (gUnk_03000B80 == 2)
        id = gUnk_03000B58;
    else
        id = gUnk_03000B58 + 6;
    gUnk_030002D0 = 0;
    gUnk_03001930 = gUnk_0300192C = 0;
    fill = 0xA0;
    dma = (volatile u32 *)0x040000D4;
    dma[0] = (u32)&fill;
    dma[1] = (u32)gUnk_03000EA0;
    dma[2] = 0x85000100;
    dma[2];
    sub_08036D3C();
    n = sub_08014C6C();
    for (i = 0; i < 6; i++)
        one(2, i, n, id, i);
    for (; i < 12; i++)
        one(3, i - 6, n, id, i);
    sub_08036564(id, gUnk_03000B58);
    sub_080366D0();
    sub_080367C0();
    sub_08035CCC(0x28, 0x1A, 2, sub_08014AB8());
    sub_08036858(id);
    dma = (volatile u32 *)0x040000D4;
    dma[0] = (u32)gUnk_03000EA0;
    dma[1] = 0x07000000;
    dma[2] = 0x84000100;
    dma[2];
    sub_0801B4BC();
}
