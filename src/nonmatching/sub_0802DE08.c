/* NONMATCHING: constant-zero registers (ROM keeps three separate zero pseudos, we share one across calls) and a P reload */
#include "global.h"

struct F {
    u8 pad_00[0xC];
    u8 *xC;
};

struct E {
    struct F *x00;
    u8 pad_04[4];
    u16 x08;
    u8 pad_0A[3];
    u8 x0D;
    u8 pad_0E[2];
    u16 x10;
    u8 pad_12[2];
};

struct P {
    struct E e[9];
    u8 pad_B4[4];
    s32 xB8;
    s32 xBC;
    s32 xC0;
    s32 xC4;
    u16 xC8;
    u8 pad_CA[0x2A];
    u8 xF4[0x800];
    u32 x8F4;
    void *x8F8;
};

struct X {
    u8 pad_00[0x48];
    u32 x48;
};

struct Z {
    u8 pad_00[0x32];
    u16 x32;
};

extern struct P *gUnk_030001C4;
extern struct X gUnk_087DED6C;
extern u16 gUnk_030012A0;
extern u16 gUnk_03001710;
extern u8 gUnk_03001730[];
extern u16 gUnk_03001930;
extern u16 gUnk_0300192C;
extern struct Z *gUnk_0807CA98;
extern u32 gUnk_0807CA08[];

#define DMA3_SET(src, dst, ctrl)                        \
    {                                                   \
        volatile u32 *dma = (volatile u32 *)0x040000D4; \
        dma[0] = (u32)(src);                            \
        dma[1] = (u32)(dst);                            \
        dma[2] = (ctrl);                                \
        dma[2];                                         \
    }

void CpuSet(const void *src, void *dst, u32 control);
void *sub_08006968(void *p);
void sub_08028068(struct E *e, u32 a);
void sub_08032788(u32 a, u32 b);

void sub_0802DE08(void)
{
    u16 z0;
    u16 z1;
    u16 save;
    s32 i;
    struct P **pp = &gUnk_030001C4;
    struct P **q;
    u32 v;
    struct X *x;

    save = (*pp)->xC8;
    x = &gUnk_087DED6C;
    z0 = gUnk_030012A0 = gUnk_03001710 = 0;
    CpuSet(&z0, (*pp), 0x0100047E);
    (*pp)->x8F8 = sub_08006968(x);
    v = x->x48;
    (*pp)->x8F4 = v;
    DMA3_SET(v, (*pp)->xF4, 0x80000400);
    (*pp)->xC8 = save;
    (*pp)->xC0 = -1;
    (*pp)->xC4 = 1;
    (*pp)->xBC = 1;
    (*pp)->xB8 = 3;
    if ((gUnk_0807CA98->x32 & 1) == 0)
        (*pp)->xB8 = 2;
    gUnk_0300192C = 0;
    gUnk_03001930 = 0;
    q = pp;
    for (i = 0; i <= 8; i++) {
        struct E *e = &(*q)->e[i];
        if (i == 2)
            e->x0D = 1;
        sub_08028068(e, gUnk_0807CA08[i]);
        if (i == 6 || i == 8)
            e->x08 += e->x00->xC[1];
        if ((u32)(i - 3) <= 5)
            e->x10 = 2;
    }
    sub_08032788(8, 3);
    *(volatile u16 *)0x04000000 |= 0xE00;
    z1 = 0;
    CpuSet(&z1, gUnk_03001730, 0x01000008);
}
