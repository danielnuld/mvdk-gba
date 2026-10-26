#include "global.h"

struct Unk {
    u8 pad0[0x30];
    u16 x30;
    u16 x32;
    u16 x34;
};

struct Pair {
    const void *a;
    const void *b;
    u32 c;
    u32 d;
};

struct Unk90 {
    u8 pad0[0x12];
    s16 x12;
};

extern u16 gUnk_030012A0;
extern u16 gUnk_03001710;
extern u16 gUnk_030009D8;
extern u8 gUnk_030000C6;
extern u8 gUnk_030000C4;
extern u8 gUnk_030000C5;
extern u8 gUnk_03000BBC;
extern s8 gUnk_03000BB4;
extern u8 gUnk_030000C0;
extern u8 gUnk_030000C2;
extern u8 gUnk_030000C3;
extern u8 gUnk_030000C7;
extern u8 gUnk_030000C8;
extern u8 gUnk_030000C1;
extern s8 gUnk_03000B80;
extern struct Unk90 gUnk_03000B90;
extern struct { u8 b0; u8 b1; u8 pad[34]; } gUnk_085DED1C[];
extern struct Unk gUnk_08829B18;
extern struct Unk gUnk_087E21D0;
extern const u8 gUnk_087E4B48[], gUnk_087E88DC[], gUnk_087EB618[], gUnk_087EF674[], gUnk_087F1714[];
extern const u8 gUnk_087F52DC[], gUnk_087F6CF0[], gUnk_087FB054[], gUnk_087FD5AC[], gUnk_08801ABC[], gUnk_088034AC[];
extern const u8 gUnk_088076D4[], gUnk_088095E0[], gUnk_0880D09C[], gUnk_0880F0A4[], gUnk_088133F0[], gUnk_08814E6C[];
extern const u8 gUnk_088184BC[], gUnk_0881A270[], gUnk_0881E02C[], gUnk_0881FE98[], gUnk_08823B74[], gUnk_08825F04[];
extern const u32 gUnk_08079778[];
extern const u32 gUnk_08079790[];

void sub_08034898(u32);
u8 sub_08014A34(void);
void sub_0807204C(s32, s32, s32);
void sub_0801C1F0(void);
void sub_08032F24(void *, u32);
void sub_08032788(u32, u32);
void sub_08029CDC(u16, u16, u16);

#define DMA3_SET(src, dst, ctrl) { volatile u32 *dma = (volatile u32 *)0x040000D4; dma[0] = (u32)(src); dma[1] = (u32)(dst); dma[2] = (ctrl); dma[2]; }

void sub_0801BF14(void)
{
    struct Pair s;
    struct Pair t;
    u16 fill;
    u8 *bbc;

    sub_08034898(0);
    gUnk_030012A0 = 0;
    gUnk_03001710 = 0;
    gUnk_030009D8 = gUnk_030000C6 = 0;
    gUnk_030000C4 = gUnk_030000C5 = 0;
    bbc = &gUnk_03000BBC;
    *bbc = sub_08014A34();
    if ((s8)gUnk_03000BBC <= 0) {
        sub_0807204C(0xF, 0x80, 0);
        gUnk_030000C4 = 1;
        if (gUnk_03000BB4 == 0)
            sub_0801C1F0();
        gUnk_030000C0 = 0x32;
        gUnk_030000C2 = 0;
        gUnk_030000C3 = gUnk_085DED1C[0].b1;
        t.a = 0;
        t.b = 0;
        t.c = (u32)&gUnk_08829B18;
        t.d = (u32)&gUnk_08829B18;
        sub_08032F24(&t, 3);
        sub_08032788(6, 3);
        *(volatile u16 *)0x04000000 = 0x1840;
        sub_08029CDC(gUnk_08829B18.x30, gUnk_08829B18.x32, gUnk_08829B18.x34);
    } else {
        sub_0807204C(0xA, 0x80, 1);
        gUnk_030000C7 = 0;
        gUnk_030000C8 = 0x1E;
        if (gUnk_03000B80 == 0) {
            switch (gUnk_03000B90.x12) {
            case 0:
                s.a = &gUnk_087E21D0;
                s.b = gUnk_087E4B48;
                break;
            case 1:
                s.a = gUnk_087E88DC;
                s.b = gUnk_087EB618;
                break;
            case 2:
                s.a = gUnk_087EF674;
                s.b = gUnk_087F1714;
                break;
            case 3:
                s.a = gUnk_087F52DC;
                s.b = gUnk_087F6CF0;
                break;
            case 4:
                s.a = gUnk_087FB054;
                s.b = gUnk_087FD5AC;
                break;
            case 5:
                s.a = gUnk_08801ABC;
                s.b = gUnk_088034AC;
                break;
            default:
                s.a = gUnk_08801ABC;
                s.b = gUnk_088034AC;
                break;
            }
        } else if (gUnk_03000B80 == 1) {
            switch (gUnk_03000B90.x12) {
            case 0:
                s.a = gUnk_088076D4;
                s.b = gUnk_088095E0;
                break;
            case 1:
                s.a = gUnk_0880D09C;
                s.b = gUnk_0880F0A4;
                break;
            case 2:
                s.a = gUnk_088133F0;
                s.b = gUnk_08814E6C;
                break;
            case 3:
                s.a = gUnk_088184BC;
                s.b = gUnk_0881A270;
                break;
            case 4:
                s.a = gUnk_0881E02C;
                s.b = gUnk_0881FE98;
                break;
            case 5:
            default:
                s.a = gUnk_08823B74;
                s.b = gUnk_08825F04;
                break;
            }
        }
        s.c = 0;
        s.d = 0;
        sub_08032F24(&s, 0);
        if (gUnk_03000B80 == 0)
            sub_08032788(gUnk_08079778[gUnk_03000B90.x12], 1);
        else if (gUnk_03000B80 == 1)
            sub_08032788(gUnk_08079790[gUnk_03000B90.x12], 1);
        *(volatile u16 *)0x04000000 = 0x1340;
        sub_08029CDC(gUnk_087E21D0.x30, gUnk_087E21D0.x32, gUnk_087E21D0.x34);
    }
    fill = 0xA0;
    DMA3_SET(&fill, 0x07000000, 0x81000100);
    gUnk_030000C1 = 0;
}
