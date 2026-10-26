#include "global.h"

extern u16 gUnk_0300192C;
extern u16 gUnk_03001930;
extern u8 gUnk_08B29054[];
extern u32 gUnk_03000288;
extern u32 gUnk_0300028C;
extern u8 gUnk_03000290;
extern u8 gUnk_03001730[];

void sub_08034898(u32 a);
void sub_0802EC34(void);
u32 sub_08006968(u8 *p);
void sub_0802F06C(void);
u32 sub_08071FE4(void);
void sub_0807204C(u32 a, u32 b, u32 c);
s32 __errno(void);
void CpuSet(const void *src, void *dst, u32 control);

void sub_0803218C(void)
{
    u16 z;
    u16 *zp;

    sub_08034898(0);
    gUnk_03001930 = gUnk_0300192C = 0;
    sub_0802EC34();
    sub_08006968(gUnk_08B29054);
    if (__errno() != 0) {
        sub_0802F06C();
    }
    if (sub_08071FE4() != 10) {
        sub_0807204C(10, 0x80, 1);
    }
    gUnk_0300028C = gUnk_03000288 = 0;
    gUnk_03000290 = 0;
    zp = &z;
    *zp = 0;
    CpuSet(zp, gUnk_03001730, 0x01000008);
}
