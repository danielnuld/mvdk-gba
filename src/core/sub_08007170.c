#include "global.h"

extern u8 gUnk_030009EC;
extern s32 gUnk_03000B54;
struct S90 {
    u8 *x00;
    u32 x04;
    u8 pad[0x18];
    u32 x20;
};
extern struct S90 gUnk_03000B90;
extern s8 gUnk_03000B80;
extern s32 gUnk_03000B44;
extern s32 gUnk_030009DC;
extern u8 gUnk_030009D0;
extern u8 gUnk_03000B5C;
extern s32 gUnk_0300002C;
extern u8 gUnk_03000B60;
extern u8 gUnk_0300192C[];
extern u8 gUnk_03001930[];
extern s32 gUnk_03000B4C;
extern s32 gUnk_03000B48;
extern s32 gUnk_03000B6C;
extern s32 gUnk_03000BB8;
extern u8 gUnk_030009E4[];
extern u8 gUnk_03001A30[];
extern u8 gUnk_03000033;

void sub_08034898();
void sub_0802BA94();
void sub_0802BC98();
void sub_0802D1D0();
void sub_0803109C();
void sub_080714A8();
void sub_080317F8();
void sub_0802BF1C();
s32 sub_0802F5C0();
void sub_0802C20C();
void sub_0802C7A4();
void sub_0802CF08();
void sub_08006968();
void sub_080386DC();
void sub_08031BF0();
void CpuSet();

void sub_08007170(void)
{
    s32 *dst;
    s32 v;
    s32 n;

    sub_08034898(2);
    sub_0802BA94();
    sub_0802BC98();
    sub_0802D1D0();
    sub_0803109C();
    sub_080714A8();
    sub_080317F8();
    gUnk_030009EC = 1;
    sub_0802BF1C();
    dst = &gUnk_03000B54;
    v = *(u16 *)(gUnk_03000B90.x00 + 8) * 0x3c;
    *dst = v + 0x3c;
    if (gUnk_03000B80 == 0) {
        if (gUnk_03000B90.x20 & 8) {
            n = gUnk_03000B44;
            if (n > 0x3c)
                *dst = v + n;
            gUnk_030009DC = sub_0802F5C0(n);
            gUnk_03000B44 = 0;
        }
    }
    sub_0802C20C();
    if (gUnk_030009D0 & 0x18)
        sub_0802C7A4();
    else
        sub_0802CF08();
    sub_08006968(gUnk_03000B90.x04);
    gUnk_03000B5C = 0;
    gUnk_0300002C = -1;
    gUnk_03000B60 = 0;
    sub_080386DC();
    sub_08031BF0(gUnk_0300192C, gUnk_03001930);
    if (gUnk_03000B90.x20 & 8) {
        gUnk_03000B4C = gUnk_03000B48;
        gUnk_03000B6C = gUnk_03000BB8;
        CpuSet(gUnk_030009E4, gUnk_03001A30, 2);
    } else {
        gUnk_03000B4C = 0;
    }
    gUnk_03000033 = 0;
}
