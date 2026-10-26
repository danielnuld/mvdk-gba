#include "global.h"

extern u8 gUnk_03000B50;
extern u8 gUnk_03001704;
extern u8 gUnk_03000B80;
extern u8 gUnk_03001F50[];
extern u8 gUnk_03007AB0[];
extern u8 gUnk_0807DD14[];
extern u8 gUnk_08B2AD88[];
extern u8 *gUnk_0300029C;

void sub_08032F68(void);
void sub_0803482C(u32 a, u32 b);
void sub_0802F060(void);
void *sub_08034854(u32 size);
void sub_0807166C(void *a, u32 b, u32 c, u32 d, u32 e);
void sub_08034884(u32 a);
void sub_080348C8(void *a, u32 b, u32 c, u32 d);
void sub_080331FC(void);
void CpuSet(const void *src, void *dst, u32 control);

void sub_08032408(void)
{
    u16 z1;
    u16 z2;
    u16 *zp;
    u8 *p;
    u8 **pp;

    gUnk_03000B50 = 0;
    gUnk_03001704 = 0;
    gUnk_03000B80 = 0;
    sub_08032F68();
    sub_0803482C((u32)gUnk_03001F50, (u32)gUnk_03007AB0);
    sub_0802F060();
    sub_0807166C(sub_08034854(0x15A4), 0x15A4, 3, 3, 8);
    sub_08034884(0);
    zp = &z1;
    *zp = 0;
    CpuSet(zp, (void *)0x05000000, 0x01000100);
    CpuSet(gUnk_0807DD14, (void *)0x05000200, 3);
    sub_080348C8(gUnk_08B2AD88, 0, 0, 0);
    pp = &gUnk_0300029C;
    *pp = p = sub_08034854(0x100C);
    zp = &z2;
    *zp = 0;
    CpuSet(zp, p, 0x01000806);
    *(u32 *)(*pp + 0x1000) = 0;
    *(u16 *)0x04000000 = 0x1140;
    sub_080331FC();
}
