#include "global.h"

struct Unk087B2FF8 {
    u8 pad_00[0x30];
    u16 x30;
    u16 x32;
    u16 x34;
};

extern u8 gUnk_03001740;
extern u8 gUnk_0300005D;
extern u8 gUnk_03000062;
extern u32 *gUnk_0807CA94;
extern u32 gUnk_030009C8;
extern u8 gUnk_03000058;
extern u32 *gUnk_080788F8;
extern u8 gUnk_03000059;
extern u8 *gUnk_080788F4;
extern u8 gUnk_0300005B;
extern u8 gUnk_0300005E;
extern u8 gUnk_0300005F;
extern u8 gUnk_085FEFE4[];
extern u8 gUnk_03000060;
extern u8 gUnk_03000061;
extern u8 gUnk_08617030[];
extern u8 gUnk_03000064;
extern u8 gUnk_03000065;
extern u16 gUnk_030012A0;
extern u16 gUnk_03001710;
extern struct Unk087B2FF8 gUnk_087B2FF8;
extern u8 gUnk_03001730[];
extern u8 gUnk_03000066[];

void sub_08034898(s32 a);
void sub_08032EB8(void *p);
s32 sub_08071FE4(u32 a);
void sub_0807204C(s32 a, s32 b, s32 c);
void sub_08029CDC(u16 a, u16 b, u16 c);
void sub_08032788(s32 a, s32 b);
void CpuSet(void *src, void *dst, u32 ctrl);
void sub_080381E4(s32 a, s32 b);
u8 sub_080111B4(u8 a);

void sub_080114D4(void)
{
    volatile u16 tmp;
    volatile u32 *dma;
    s16 i;

    sub_08034898(0);
    gUnk_03001740 = 0;
    gUnk_0300005D = gUnk_03000062 = 0;
    if (*gUnk_0807CA94 != 0) {
        gUnk_0300005D = gUnk_03000062 = 1;
    }
    if (gUnk_030009C8 == 4) {
        gUnk_03000058 = 4;
    } else if (gUnk_030009C8 - 0x18 <= 1 && gUnk_0300005D != 0) {
        gUnk_03000058 = 3;
    } else {
        if ((*gUnk_080788F8 & 1) != 0 && gUnk_0300005D != 0) {
            gUnk_03000058 = gUnk_03000059 = 3;
        } else {
            gUnk_03000058 = gUnk_03000059 = *gUnk_080788F4;
        }
    }
    gUnk_0300005B = 0;
    gUnk_0300005E = 0;
    gUnk_0300005F = gUnk_085FEFE4[1];
    gUnk_03000060 = 0;
    gUnk_03000061 = gUnk_08617030[1];
    gUnk_03000064 = 0;
    gUnk_03000065 = 0;
    gUnk_030012A0 = 0;
    gUnk_03001710 = 0;
    sub_08032EB8(&gUnk_087B2FF8);
    tmp = 0xA0;
    dma = (volatile u32 *)0x040000D4;
    dma[0] = (u32)&tmp;
    dma[1] = 0x07000000;
    dma[2] = 0x81000100;
    if (sub_08071FE4(dma[2]) != 10)
        sub_0807204C(10, 0x80, 1);
    sub_08029CDC(gUnk_087B2FF8.x30, gUnk_087B2FF8.x32, gUnk_087B2FF8.x34);
    *(volatile u16 *)0x04000000 = 0x1B40;
    sub_08032788(1, 3);
    tmp = 0;
    CpuSet((void *)&tmp, gUnk_03001730, 0x01000008);
    sub_080381E4(0, 0);
    for (i = 0; i < 3; i++)
        gUnk_03000066[i] = sub_080111B4(i);
}
