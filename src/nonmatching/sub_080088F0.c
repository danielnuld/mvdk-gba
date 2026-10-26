/* NONMATCHING: the loop prelude keeps &gUnk_0807820C in ip (ldr r7; mov ip,r7; mov r1,ip) and mixes r4/r3 for the loop locals; stack frame and prologue match */
#include "global.h"

struct Unk03000B90 {
    u8 pad[0x20];
    u32 x20;
};

extern u16 gUnk_03001930;
extern u16 gUnk_0300192C;
extern s32 gUnk_030009C0;
extern u32 gUnk_03000EA0;
extern u32 gUnk_03000E80;
extern u8 *gUnk_0807820C;
extern u8 gUnk_030009EC;
extern u32 gUnk_03001A1C;
extern u8 gUnk_030009D0;
extern struct Unk03000B90 gUnk_03000B90;
extern u32 gUnk_03000E90;
extern s8 gUnk_03000B58;

void sub_0803D248(u32, u16 *, u16 *, u16 *);
void sub_08031AD4(u16 *);
void sub_080322A8(u16 *, u16 *, u16 *);
void sub_0802BA38(u32, u32, u32, u32);
void sub_0801B4BC(void);

void sub_080088F0(void)
{
    struct { u32 a; u16 s[3]; } l;
    u16 *p4, *p6, *p8;
    u32 i;
    u16 v;
    volatile u32 *dma;

    p4 = &l.s[0];
    *p4 = 0;
    v = gUnk_03001930;
    p6 = &l.s[1];
    *p6 = v;
    v = gUnk_0300192C;
    p8 = &l.s[2];
    *p8 = v;
    *(volatile u16 *)0x04000000 &= 0xFF7F;
    l.a = 0xA0;
    dma = (volatile u32 *)0x040000D4;
    dma[0] = (u32)&l.a;
    dma[1] = (u32)&gUnk_03000EA0;
    dma[2] = 0x85000100;
    dma[2];
    sub_0803D248((u32)(gUnk_030009C0 - 10) < 2, p4, p6, p8);
    sub_08031AD4(p4);
    sub_080322A8(p4, p6, p8);
    dma[0] = (u32)&gUnk_03000EA0;
    dma[1] = 0x07000000;
    dma[2] = 0x80000200;
    dma[2];
    sub_0802BA38(gUnk_03000E80, 6, (u32)gUnk_0807820C + 0x800C, 6);
    if (gUnk_030009EC != 0 || gUnk_030009C0 == 10 || gUnk_030009C0 == 11 || (gUnk_03001A1C & 0x1000)) {
        i = 0;
        if (i < *(u32 *)(gUnk_0807820C + 0xC00C)) {
            volatile u32 *d2 = (volatile u32 *)0x040000D4;
            do {
                d2[0] = (u32)(gUnk_0807820C + 0x800C + i * 2);
                d2[1] = gUnk_03000E80 + i * 2;
                d2[2] = 0x80000400;
                d2[2];
                if ((gUnk_030009D0 & 0x18) == 0) {
                    if (gUnk_03000B58 != 2 || !(gUnk_03000B90.x20 & 2)) {
                        d2[0] = (u32)(gUnk_0807820C + 0xA00C + i * 2);
                        d2[1] = gUnk_03000E90 + i * 2;
                        d2[2] = 0x80000400;
                        d2[2];
                    }
                }
                i += 0x400;
            } while (i < *(u32 *)(gUnk_0807820C + 0xC00C));
        }
        gUnk_030009EC = 0;
    }
    sub_0801B4BC();
}
