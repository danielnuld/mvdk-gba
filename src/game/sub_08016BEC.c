#include "global.h"

struct Cnt {
    u8 pad0[4];
    u16 x04;
    u16 x06;
};

struct Reg {
    u8 pad0[0xC];
    u16 xC;
};

struct Load {
    const void *a;
    const void *b;
    const void *c;
    u32 d;
};

extern u16 gKeysPressed;
extern s8 gUnk_03000081;
extern s8 gUnk_03000082;
extern s8 gUnk_03000083;
extern s8 gUnk_03000085, gUnk_03000086, gUnk_03000087, gUnk_03000088, gUnk_03000089, gUnk_0300008A, gUnk_0300008B;
extern s8 gUnk_0300008C, gUnk_0300008D, gUnk_0300008E, gUnk_0300008F, gUnk_03000090, gUnk_03000091, gUnk_03000092;
extern struct Cnt *gUnk_03000094;
extern void *gUnk_03000070;
extern u16 *gUnk_03000074;
extern u16 gUnk_03000078;
extern s8 gUnk_03000B80;
extern s8 gUnk_03000BD4;
extern u8 gUnk_03000C28;
extern struct Reg gUnk_03001730;
extern u32 gUnk_08079504[];
extern u32 gUnk_08079534[];
extern const u8 gUnk_087CB20C[];
extern const u8 gUnk_087B8A08[];
extern const u8 gUnk_087C81C8[];
extern u8 gUnk_085E1F2C[], gUnk_085E2870[], gUnk_085E0AC4[], gUnk_085C240C[], gUnk_085C7A78[], gUnk_085E3590[];

void sub_08029C20(void);
void sub_080331FC(void);
u8 sub_08015238(u32);
void sub_080150F0(u32);
void sub_08016260(void);
void sub_080161AC(void);
void sub_08016654(void);
void sub_080163F4(void);
u8 sub_08029F7C(void);
void sub_08032F24(void *, u32);
void sub_08032788(u32, u32);
void CpuSet(void *src, void *dst, u32 ctrl);
void *sub_08006968(const void *);
void sub_08029CDC(u16, u16, u16);
void sub_0801562C(void);
void sub_08015A54(void);
void sub_08015C68(void);
void sub_08015F78(void);
void sub_08016964(void);
void sub_08016B2C(void);
void sub_0801B288(s8 *, s8 *, s16, void *);
void sub_0801711C(void);

#define DISPCNT (*(volatile u16 *)0x04000000)

void sub_08016BEC(void)
{
    s32 m;

    sub_08029C20();
    sub_080331FC();
    m = gUnk_03000083;
    if (m != 0) {
        gUnk_03001730.xC = gUnk_03000094->x04 = 0;
        switch (gUnk_03000083) {
        case 1:
            if (sub_08015238(1))
                gUnk_03000083 = 3;
            break;
        case 2:
            if (sub_08015238(0)) {
                s32 r = gUnk_03000082;

                if (r != 1)
                    r = 0;
                gUnk_03000082 = r;
                gUnk_03000083 = 0;
                DISPCNT = 0x1D40;
            } else if (gUnk_03000094->x06 != 0) {
                gUnk_03000094->x06--;
            } else if (gKeysPressed & 0x110) {
                sub_08016260();
            } else if (gKeysPressed & 0x220) {
                sub_080161AC();
            }
            break;
        case 6:
            sub_080150F0(1);
            gUnk_03000083 = 5;
            break;
        case 4:
            if (sub_08015238(1))
                gUnk_03000083 = 6;
            break;
        case 5:
            if (sub_08015238(0)) {
                s32 r = gUnk_03000082;

                if (r != 3)
                    r = 2;
                gUnk_03000082 = r;
                gUnk_03000083 = 0;
                DISPCNT = 0x1D40;
            } else if (gUnk_03000094->x06 != 0) {
                gUnk_03000094->x06--;
            } else if (gKeysPressed & 0x110) {
                sub_08016654();
            } else if (gKeysPressed & 0x220) {
                sub_080163F4();
            }
            break;
        case 3:
            sub_080150F0(0);
            gUnk_03000083 = 2;
            break;
        case 11:
            if (sub_08015238(1))
                gUnk_03000083 = 13;
            break;
        case 12:
            if (sub_08015238(0)) {
                gUnk_03000082 = 1;
                gUnk_03000083 = 0;
                DISPCNT = 0x1D40;
            }
            break;
        case 13:
            gUnk_03000083 = 12;
            sub_080150F0(2);
            break;
        case 14:
            if (sub_08015238(1))
                gUnk_03000083 = 16;
            break;
        case 15:
            if (sub_08015238(0)) {
                gUnk_03000082 = 3;
                gUnk_03000083 = 0;
                DISPCNT = 0x1D40;
            }
            break;
        case 16:
            gUnk_03000083 = 15;
            sub_080150F0(3);
            break;
        case 7:
            if (sub_08029F7C()) {
                struct Load s1;
                u16 f1;

                s1.a = gUnk_087CB20C;
                s1.b = gUnk_087CB20C;
                s1.c = gUnk_087CB20C;
                s1.d = gUnk_08079534[gUnk_03000BD4 - 1];
                sub_08032F24(&s1, 3);
                sub_08032788(gUnk_08079504[gUnk_03000BD4 - 1], 3);
                f1 = 0;
                CpuSet(&f1, gUnk_03000074, (gUnk_03000078 >> 1) | 0x01000000);
                gUnk_03000070 = sub_08006968(gUnk_087CB20C);
                gUnk_03000083 = 8;
                sub_08029CDC(0x3D42, 0xA0A0, 0);
            }
            break;
        case 8:
            if (gUnk_03000C28 == 0) {
                gUnk_03000B80 = 1;
                gUnk_03000083 = 0;
                gUnk_03000082 = 3;
                DISPCNT = 0x1D40;
            }
            break;
        case 9:
            if (sub_08029F7C()) {
                struct Load s2;
                u16 f2;

                s2.a = gUnk_087B8A08;
                s2.b = gUnk_087B8A08;
                s2.c = gUnk_087B8A08;
                s2.d = (u32)gUnk_087C81C8;
                sub_08032F24(&s2, 3);
                f2 = 0;
                CpuSet(&f2, gUnk_03000074, (gUnk_03000078 >> 1) | 0x01000000);
                sub_08032788(0x11, 3);
                gUnk_03000070 = sub_08006968(gUnk_087B8A08);
                gUnk_03000083 = 10;
                sub_08029CDC(0x3D42, 0xA0A0, 0);
            }
            break;
        case 10:
            if (gUnk_03000C28 == 0) {
                gUnk_03000B80 = 0;
                gUnk_03000083 = 0;
                gUnk_03000082 = 1;
                DISPCNT = 0x1D40;
            }
            break;
        }
    } else {
        if (gUnk_03000B80 == 0 ? gUnk_03000081 <= 5 : gUnk_03000081 <= 6) {
            gUnk_03000094->x04 += 0x50;
            gUnk_03001730.xC = gUnk_03000094->x04 >> 8;
        } else {
            gUnk_03001730.xC = gUnk_03000094->x04 = m;
        }
        switch (gUnk_03000082) {
        case 0:
            sub_0801562C();
            break;
        case 1:
            sub_08015A54();
            break;
        case 2:
            sub_08015C68();
            break;
        case 3:
            sub_08015F78();
            break;
        case 4:
            sub_08016964();
            break;
        case 5:
            sub_08016B2C();
            break;
        }
    }
    sub_0801B288(&gUnk_03000085, &gUnk_0300008D, 6, gUnk_085E1F2C);
    sub_0801B288(&gUnk_03000088, &gUnk_03000090, 0x12, gUnk_085E2870);
    sub_0801B288(&gUnk_03000086, &gUnk_0300008E, 2, gUnk_085E0AC4);
    sub_0801B288(&gUnk_03000087, &gUnk_0300008F, 2, gUnk_085E0AC4);
    sub_0801B288(&gUnk_03000089, &gUnk_03000091, 2, gUnk_085C240C);
    sub_0801B288(&gUnk_0300008A, &gUnk_03000092, 0x12, gUnk_085C7A78);
    sub_0801B288(&gUnk_0300008B, &gUnk_0300008C, 0x12, gUnk_085E3590);
    sub_0801711C();
}
