#include "global.h"

struct Anim {
    u8 x00;
    u8 x01;
    u8 pad[0x22];
};

extern u16 gUnk_030002D2;
extern s8 gUnk_030002E8;
extern s8 gUnk_030002E9;
extern u8 gUnk_030002EA;
extern u8 gUnk_030002EB;
extern u8 gUnk_030002EC;
extern u8 gUnk_030002ED;
extern u8 gUnk_030002EE;
extern u8 gUnk_030002EF;
extern struct Anim gUnk_085E1F2C[];
extern struct Anim gUnk_085E0AC4[];
extern struct Anim gUnk_085C7A78[];
extern u32 gUnk_087DCC50[];
extern u16 gUnk_03001730[];

void sub_08034898(s32 i);
void sub_08032F24(u32 *p, u32 n);
void CpuSet(void *src, void *dst, u32 ctrl);
void sub_08029C9C(void *p);
void sub_08032788(u32 a, u32 b);
u32 sub_08071FE4(void);
void sub_0807204C(u32 a, u32 b, u32 c);

void sub_08035388(void)
{
    u32 st[4];
    u16 z0, z1;

    gUnk_030002D2 = 0;
    sub_08034898(0);
    gUnk_030002E8 = gUnk_030002E9 = gUnk_030002EB = 0;
    gUnk_030002EA = 1;
    gUnk_030002EC = gUnk_085E1F2C[0].x01;
    gUnk_030002ED = gUnk_085E0AC4[0].x01;
    gUnk_030002EE = gUnk_085E0AC4[1].x01;
    gUnk_030002EF = gUnk_085C7A78[0].x01;
    st[0] = 0;
    st[1] = 0;
    st[2] = (u32)gUnk_087DCC50;
    st[3] = (u32)gUnk_087DCC50;
    sub_08032F24(st, 3);
    *(volatile u16 *)0x04000000 = 0x1D40;
    z0 = 0;
    CpuSet(&z0, (void *)gUnk_087DCC50[0x10], ((gUnk_087DCC50[0x11] - gUnk_087DCC50[0x10]) >> 1 & 0x1FFFFF) | 0x1000000);
    z1 = 0;
    CpuSet(&z1, (void *)gUnk_087DCC50[0x11], ((gUnk_087DCC50[0x12] - gUnk_087DCC50[0x11]) >> 1 & 0x1FFFFF) | 0x1000000);
    gUnk_03001730[0] = 0;
    gUnk_03001730[2] = 0;
    gUnk_03001730[4] = 0;
    gUnk_03001730[6] = 0;
    gUnk_03001730[1] = 0;
    gUnk_03001730[3] = 0;
    gUnk_03001730[5] = 0;
    gUnk_03001730[7] = 0;
    sub_08029C9C(gUnk_087DCC50);
    sub_08032788(2, 3);
    if (sub_08071FE4() != 0xB)
        sub_0807204C(0xB, 0x80, 1);
}
