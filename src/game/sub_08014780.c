#include "global.h"

struct Row {
    u8 pad[8];
    u32 x8;
    u8 pad2[0x18];
};

extern u16 gUnk_03001930;
extern u16 gUnk_0300192C;
extern u16 gUnk_03000040;
extern u8 gUnk_03000EA0[];
extern u8 gUnk_03000C28;
extern struct Row gUnk_085FEFE4[];
extern u8 gUnk_0300005E;
extern u8 gUnk_0300005B;
extern u8 gUnk_03000058;

void sub_08012D24(void);
void sub_0801B2CC(u32);
void sub_080128EC(void);
void sub_080129C0(void);
void sub_08012568(void);
void sub_08012680(void);
void sub_08012798(void);
void sub_08014118(void);
void sub_0801456C(void);
void sub_0801B4BC(void);

#define DMA3_SET(src, dst, ctrl) { volatile u32 *dma = (volatile u32 *)0x040000D4; dma[0] = (u32)(src);                            dma[1] = (u32)(dst);                            dma[2] = (ctrl);                                dma[2];                                     }

void sub_08014780(void)
{
    u32 v;

    gUnk_03001930 = gUnk_0300192C = gUnk_03000040 = 0;
    v = 0xA0;
    DMA3_SET(&v, gUnk_03000EA0, 0x85000100);
    sub_08012D24();
    if (gUnk_03000C28 == 0)
        sub_0801B2CC(gUnk_085FEFE4[gUnk_0300005E].x8);
    if (gUnk_0300005B == 3) {
        sub_080128EC();
    } else if (gUnk_0300005B == 2) {
        *(u16 *)0x04000050 = 0x3B44;
        *(u16 *)0x04000052 = 0x808;
    } else if (gUnk_03000058 <= 3) {
        sub_080129C0();
    } else if (gUnk_03000058 == 4) {
        sub_08012568();
    } else if (gUnk_03000058 == 5) {
        sub_08012680();
    } else {
        sub_08012798();
    }
    sub_08014118();
    sub_0801456C();
    DMA3_SET(gUnk_03000EA0, 0x07000000, 0x84000100);
    sub_0801B4BC();
}
