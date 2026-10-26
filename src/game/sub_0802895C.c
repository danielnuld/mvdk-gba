#include "global.h"

struct AnimState {
    void *def;
    u16 x4;
    u16 x6;
    u16 x8;
    u16 xA;
    u8 xC;
    u8 xD;
    u16 xE;
    u8 x10;
    u8 pad11[3];
};

struct G {
    struct AnimState anim[14];
    u32 x118;
    u32 x11C;
    u8 x120[0x1000];
    s32 x1120;
    s32 x1124;
    u8 pad1128[0xC];
    u16 x1134;
    u16 x1136;
    u16 x1138;
    u16 x113A;
    u8 pad113C[2];
    s16 x113E;
    s16 x1140;
    u8 pad1142[2];
    u16 *x1144;
    u16 *x1148;
    u32 x114C;
};

struct Scene {
    u8 pad00[0x30];
    u16 x30;
    u16 x32;
    u16 x34;
    u8 pad36[0xA];
    u32 x40;
    u32 x44;
};

struct B {
    u32 pad:3;
    u32 f:2;
    u32 g:1;
};

struct Lvl {
    u8 pad00[0x13];
    u8 x13;
    u8 pad14[8];
};

struct Sfx {
    u8 pad00[9];
    u8 x09;
    u8 pad0A[2];
};

extern struct G *gUnk_030000FC;
extern u16 gUnk_030012A0;
extern u16 gUnk_03001710;
extern u16 gUnk_03000100;
extern s32 gUnk_030009C8;
extern u16 gUnk_0300192C;
extern u16 gUnk_03001930;
extern struct Scene gUnk_088754F8;
extern s32 gUnk_08079998[];
extern u32 gUnk_080799D0[];
extern struct B *gUnk_080788FC;
extern u16 gUnk_08B3A4DC;
extern struct Lvl gUnk_08B3A4E0[];
extern u16 gUnk_08D7B10C;
extern struct Sfx gUnk_08D7B110[];
extern u8 gUnk_03001730[];

void sub_08034898(u32);
void sub_08029CDC(u16 a, u16 b, u16 c);
u16 sub_08032EB8(void *p);
u32 sub_08006968(void *);
void *sub_08034854(u32 size);
void CpuSet(void *src, void *dst, u32 ctrl);
void sub_08028474(s32 a);
void sub_08028068(struct AnimState *a, s32 idx);
void sub_08032788(u32, u32);
s32 sub_08071FE4(void);
void sub_0807204C(u32, u32, u32);
u32 sub_08014950(u8 id, u32 bits);

void sub_0802895C(void)
{
    u16 z0;
    u16 z1;
    s32 i;
    struct G *g;
    u32 z;

    sub_08034898(0);
    gUnk_030012A0 = z = 0;
    gUnk_03001710 = z;
    sub_08029CDC(gUnk_088754F8.x30, gUnk_088754F8.x32, gUnk_088754F8.x34);
    *(volatile u16 *)0x04000000 = sub_08032EB8(&gUnk_088754F8) | 0x300;
    sub_08006968(&gUnk_088754F8);
    gUnk_030000FC = g = sub_08034854(0x1150);
    z0 = z;
    CpuSet(&z0, g, 0x010008A8);
    if (gUnk_030009C8 == 0x1E) {
        gUnk_030000FC->x1120 = 2;
        gUnk_030000FC->x1134 = gUnk_03000100;
    } else {
        gUnk_03000100 = z;
    }
    sub_08028474(gUnk_030000FC->x1120);
    if (gUnk_030009C8 == 0x1E)
        gUnk_030000FC->x1124 = 1;
    gUnk_030000FC->x118 = gUnk_088754F8.x40;
    gUnk_030000FC->x11C = gUnk_088754F8.x44;
    gUnk_0300192C = 0;
    gUnk_03001930 = 0;
    for (i = 0; i < 14; i++)
        sub_08028068(&gUnk_030000FC->anim[i], gUnk_08079998[i]);
    gUnk_030000FC->anim[4].xC = 0xE;
    gUnk_030000FC->x1136 = gUnk_080788FC->f;
    gUnk_030000FC->x1138 = gUnk_080788FC->g;
    sub_08032788(3, 3);
    gUnk_030000FC->x1144 = sub_08034854(gUnk_08B3A4DC * 2);
    gUnk_030000FC->x113E = 0;
    for (i = 0; i < gUnk_08B3A4DC; i++) {
        if (gUnk_08B3A4E0[i].x13 == 0)
            gUnk_030000FC->x1144[gUnk_030000FC->x113E++] = i;
    }
    gUnk_030000FC->x1148 = sub_08034854(gUnk_08D7B10C * 2);
    gUnk_030000FC->x1140 = 0;
    for (i = 0; i < gUnk_08D7B10C; i++) {
        if (gUnk_08D7B110[i].x09 == 0)
            gUnk_030000FC->x1148[gUnk_030000FC->x1140++] = i;
    }
    if (sub_08071FE4() != 0xA)
        sub_0807204C(0xA, 0x80, 1);
    for (i = 7; i > 0; i--) {
        if (sub_08014950(0, gUnk_080799D0[i]) == 1 || sub_08014950(1, gUnk_080799D0[i]) == 1
            || sub_08014950(2, gUnk_080799D0[i]) == 1)
            break;
    }
    gUnk_030000FC->x113A = i + 1;
    gUnk_030000FC->x114C = *(u32 *)gUnk_080788FC;
    z1 = 0;
    CpuSet(&z1, gUnk_03001730, 0x01000008);
}
