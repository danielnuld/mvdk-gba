/* NONMATCHING: 60 lines. gUnk_03000BD8 s8 gives the ROM -2 mask; volatile z1 puts its zero in r6 shared with the QI stores. Left: ROM uses a second zero (r8) for the u16 global stores after the sub_08071FE4 join while the strb stores keep r6 (mode-specific CSE/GCSE?); ours shares r6 for all; also the gUnk_03000B80 load is ldrsb (ROM ldrb+lsl+asr) and z2/BD0 zero sharing at the end. Chained assignments do not help. */
#include "global.h"

struct Arg {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
};

extern u16 *gUnk_0300007C;
extern u16 *gUnk_03000094;
extern u16 gUnk_030009D8;
extern u8 gUnk_03001740;
extern s8 gUnk_03000BBC;
extern u8 gUnk_03000085;
extern u8 gUnk_03000086;
extern u8 gUnk_03000087;
extern u8 gUnk_03000088;
extern u8 gUnk_03000089;
extern u8 gUnk_0300008A;
extern u8 gUnk_0300008B;
extern u8 gUnk_0300008C;
extern u8 gUnk_0300008D;
extern u8 gUnk_0300008E;
extern u8 gUnk_0300008F;
extern u8 gUnk_03000090;
extern u8 gUnk_03000091;
extern u8 gUnk_03000092;
extern u8 gUnk_085E1F2C[];
extern u8 gUnk_085E0AC4[];
extern u8 gUnk_085E2870[];
extern u8 gUnk_085C240C[];
extern u8 gUnk_085C7A78[];
extern u8 gUnk_085E3590[];
extern s8 gUnk_03000BD4;
extern u8 gUnk_03000B58;
extern s8 gUnk_03000BD8;
extern u8 gUnk_03000B74;
extern u8 gUnk_03000B80;
extern u8 gUnk_03000080;
extern u8 gUnk_03000081;
extern u8 gUnk_03000082;
extern u8 gUnk_03000083;
extern u16 gUnk_030012A0;
extern u16 gUnk_03001710;
extern u16 gUnk_03001930;
extern u16 gUnk_0300192C;
extern u8 gUnk_03001BDC;
extern u8 gUnk_087CB20C[];
extern u8 gUnk_087B8A08[];
extern u8 gUnk_087C81C8[];
extern u8 gUnk_087D9894[];
extern u32 gUnk_08079534[];
extern u32 gUnk_08079504[];
extern u32 gUnk_0807951C[];
extern u32 gUnk_080794EC[];
extern u32 gUnk_03000070;
extern u16 gUnk_03000078;
extern u16 *gUnk_03000074;
extern u8 gUnk_03000BD0;
extern u8 gUnk_03001730[];

void sub_08034898(u32 a);
u32 sub_08034854(u32 a);
void CpuSet(const void *src, void *dst, u32 control);
u32 sub_08071FE4(void);
void sub_0807204C(u32 a, u32 b, u32 c);
void sub_08032F24(struct Arg *s, s32 v);
void sub_08032788(u32 a, u32 b);
u32 sub_08006968(u8 *a);
u32 sub_08072144();
void sub_08029C9C(u8 *a);

void sub_08015280(void)
{
    struct Arg s;
    volatile u16 z1;
    u16 z2;
    u16 z3;
    u8 *p;
    s8 mode;
    u8 m8;
    volatile u32 *dma;
    u16 **d;
    u16 *q;
    u16 **d74;
    u16 *q2;

    sub_08034898(0);
    d = &gUnk_0300007C;
    *d = (u16 *)sub_08034854(0x20);
    d = &gUnk_03000094;
    q = (u16 *)sub_08034854(0x38);
    *d = q;
    z1 = 0;
    CpuSet((void *)&z1, q, 0x0100001C);
    if (sub_08071FE4() != 0xB) {
        sub_0807204C(0xB, 0x80, 1);
    }
    gUnk_03000094[2] = 0;
    gUnk_030009D8 = 0;
    gUnk_03001740 = 0;
    if (gUnk_03000BBC <= 0) {
        gUnk_03000BBC = 1;
    }
    gUnk_03000085 = gUnk_03000086 = gUnk_03000088 = gUnk_03000089 = gUnk_0300008A = gUnk_0300008B = 0;
    gUnk_03000087 = 1;
    gUnk_0300008D = gUnk_085E1F2C[1];
    gUnk_0300008E = gUnk_085E0AC4[1];
    gUnk_0300008F = gUnk_085E0AC4[0x25];
    gUnk_03000090 = gUnk_085E2870[1];
    gUnk_03000091 = gUnk_085C240C[1];
    gUnk_03000092 = gUnk_085C7A78[1];
    gUnk_0300008C = gUnk_085E3590[1];
    gUnk_03000BD4 = gUnk_03000B58;
    gUnk_03000BD8 = gUnk_03000B74;
    m8 = gUnk_03000B80;
    mode = m8;
    if (mode == 0) {
        gUnk_03000BD8 &= ~1;
    }
    gUnk_03000080 = gUnk_03000BD8;
    gUnk_03000081 = gUnk_03000BD4;
    gUnk_030012A0 = 0;
    gUnk_03001710 = 0;
    gUnk_03001930 = 0;
    gUnk_0300192C = 0;
    gUnk_03001BDC = 0;
    gUnk_03000083 = 0;
    if (mode == 1) {
        gUnk_03000082 = 2;
        gUnk_03000BD4 = gUnk_03000081 = gUnk_03000BD4 + 1;
        p = gUnk_087CB20C;
        s.a = (u32)p;
        s.b = (u32)p;
        s.c = (u32)p;
        s.d = gUnk_08079534[gUnk_03000BD4 - 1];
        sub_08032F24(&s, 2);
        sub_08032788(gUnk_08079504[gUnk_03000BD4 - 1], 3);
        gUnk_03000070 = sub_08006968(p);
    } else if (mode == 4) {
        gUnk_03000B80 = 0;
        gUnk_03000082 = 1;
        gUnk_03000BD4 = 6;
        gUnk_03000081 = 6;
        p = gUnk_087B8A08;
        s.a = (u32)p;
        s.b = (u32)p;
        s.c = (u32)p;
        s.d = (u32)gUnk_087C81C8;
        sub_08032F24(&s, 3);
        sub_08032788(0x11, 3);
        gUnk_03000070 = sub_08006968(p);
    } else if (mode == 5) {
        gUnk_03000B80 = 1;
        gUnk_03000082 = 3;
        gUnk_03000BD4 = 7;
        gUnk_03000081 = 7;
        p = gUnk_087CB20C;
        s.a = (u32)p;
        s.b = (u32)p;
        s.c = (u32)p;
        s.d = (u32)gUnk_087D9894;
        sub_08032F24(&s, 3);
        sub_08032788(0x18, 3);
        gUnk_03000070 = sub_08006968(p);
    } else if (mode == 2) {
        gUnk_03000BD8 = 0;
        gUnk_03000082 = 0;
        gUnk_03000B80 = 0;
        p = gUnk_087B8A08;
        s.a = (u32)p;
        s.b = (u32)p;
        s.c = (u32)p;
        s.d = gUnk_0807951C[gUnk_03000BD4];
        sub_08032F24(&s, 3);
        sub_08032788(gUnk_080794EC[gUnk_03000BD4], 3);
        gUnk_03000070 = sub_08006968(p);
    } else if (mode == 3) {
        gUnk_03000BD8 = 0;
        gUnk_03000082 = 2;
        gUnk_03000B80 = 1;
        p = gUnk_087CB20C;
        s.a = (u32)p;
        s.b = (u32)p;
        s.c = (u32)p;
        s.d = gUnk_08079534[gUnk_03000BD4];
        sub_08032F24(&s, 3);
        sub_08032788(gUnk_08079504[gUnk_03000BD4], 3);
        gUnk_03000070 = sub_08006968(p);
    } else {
        gUnk_03000082 = 0;
        p = gUnk_087B8A08;
        s.a = (u32)p;
        s.b = (u32)p;
        s.c = (u32)p;
        s.d = gUnk_0807951C[gUnk_03000BD4];
        sub_08032F24(&s, 3);
        sub_08032788(gUnk_080794EC[gUnk_03000BD4], 3);
        gUnk_03000070 = sub_08006968(p);
    }
    gUnk_03000078 = 0x800;
    d74 = &gUnk_03000074;
    q2 = (u16 *)sub_08034854(0x800);
    *d74 = q2;
    z2 = 0;
    CpuSet(&z2, q2, (gUnk_03000078 >> 1) | 0x01000000);
    gUnk_03000BD0 = 0;
    z3 = 0xA0;
    dma = (volatile u32 *)0x040000D4;
    dma[0] = (u32)&z3;
    dma[1] = 0x07000000;
    dma[2] = 0x81000100;
    dma[2];
    if (sub_08072144() != 0) {
        sub_0807204C(0xA, 0x80, 1);
    }
    sub_08029C9C(gUnk_087B8A08);
    *(volatile u16 *)0x04000000 = 0x1D40;
    z3 = 0;
    CpuSet(&z3, gUnk_03001730, 0x01000008);
}
