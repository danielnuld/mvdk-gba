#include "global.h"

struct Arg {
    const void *a;
    const void *b;
    const void *c;
    u32 d;
};

extern u8 gUnk_03001740;
extern s32 gUnk_03000BE0;
extern s32 gUnk_030000B0;
extern u16 gUnk_030012A0;
extern u16 gUnk_03001710;
extern const u8 gUnk_08867560[];
extern const u8 gUnk_0886A328[];
extern const u8 gUnk_0886CFCC[];
extern u32 gUnk_030000A4;
extern u16 gUnk_03000BE4;
extern u16 gUnk_03000BE8;
extern s32 gUnk_03000B54;
extern u8 gUnk_030000A8;
extern u8 gUnk_030000A9;
extern u16 gUnk_030000AA;
extern u16 gUnk_03000030[];

void sub_08034898(u32);
void sub_08071CD4(void);
void sub_08032F24(struct Arg *, u32);
u32 sub_08006968(const void *);
s32 sub_08071FE4(void);
void sub_0807204C(u32, u32, u32);
void sub_08033C74(void);
void sub_08029CDC(u16, u16, u16);
void sub_08032788(u32, u32);

void sub_0801B55C(void)
{
    struct Arg arg;
    u16 v;

    sub_08034898(0);
    sub_08071CD4();
    gUnk_03001740 = 0;
    gUnk_03000BE0 = 0;
    gUnk_030000B0 = -1;
    gUnk_030012A0 = 0;
    gUnk_03001710 = 0;
    arg.a = gUnk_08867560;
    arg.b = gUnk_0886A328;
    arg.c = gUnk_0886CFCC;
    arg.d = 0;
    sub_08032F24(&arg, 0);
    gUnk_030000A4 = sub_08006968(gUnk_0886CFCC);
    v = 0xA0;
    {
        volatile u32 *dma = (volatile u32 *)0x040000D4;
        dma[0] = (u32)&v;
        dma[1] = 0x07000000;
        dma[2] = 0x81000100;
        dma[2];
    }
    gUnk_03000BE4 = 0;
    gUnk_03000BE8 = 0;
    gUnk_03000B54 = 0;
    if (sub_08071FE4() != 0xA)
        sub_0807204C(0xA, 0x80, 1);
    sub_08033C74();
    sub_08029CDC(((u16 *)gUnk_08867560)[0x18], ((u16 *)gUnk_08867560)[0x19], ((u16 *)gUnk_08867560)[0x1A]);
    sub_08032788(0, 3);
    gUnk_030000A8 = 0;
    gUnk_030000A9 = 3;
    gUnk_030000AA = 0;
}
