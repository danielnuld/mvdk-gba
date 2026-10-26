#include "global.h"

struct E {
    s32 x0;
    s32 x4;
    s32 x8;
    u8 d[8];
};

struct T {
    s32 n;
};

struct P {
    struct E e[4];
    struct T *x50;
};

struct Lvl {
    u8 pad00[4];
    u32 x04;
};

struct Cur {
    struct Lvl *x00;
    u8 pad04[0xC];
    s16 x10;
    s16 x12;
    u8 pad14[0xC];
    u32 x20;
};

extern u8 gUnk_03000C14;
extern s8 gUnk_03000DDC;
extern u16 gKeysPressed;
extern struct Cur gUnk_03000B90;
extern u8 gUnk_03001A30[];
extern struct P gUnk_03000E00;
extern s32 gUnk_03000108;
extern u16 gUnk_030009D8;
extern u8 gUnk_03000C1C;
extern s8 gUnk_03000BB4;
extern s8 gUnk_03000B80;
extern u32 gUnk_08B2CA5C;
extern u32 gUnk_08B2CDF4;
extern u32 gUnk_080788B0[];
extern u32 gUnk_080788C8[];
extern u8 gUnk_03000B58;
extern u8 gUnk_03000B74;
extern s32 gUnk_03000B54;

void sub_08029C20(void);
void sub_080331FC(void);
s32 sub_08071990(u32, u32, u32, u32, u32, u32, u32);
s32 sub_0802F7B8(struct P *p, s32 amount);
void sub_08071D9C(s32);
u32 sub_080721A8(s32);
s32 sub_0802FC88(void);
void sub_080300CC(u32);
void sub_08030DA0(s32);
u32 sub_08030DE8(void);
void sub_080070E8(u32 a, u32 b);
u8 sub_080148F0(u32 a);
void sub_080148A4(u32 a, u32 b);
void sub_0800F6EC(s32 a, s32 b);
void sub_08004428(u32 a);
void sub_0802D468(u32 a, u32 b, u32 c, u32 d);
s32 sub_0802F5C0(s32 n);
void sub_08031C1C(void);

void sub_080296A4(void)
{
    s32 st = 0;
    s32 m;

    sub_08029C20();
    if (gUnk_03000C14 > 0x1E) {
        st = 0x32;
        sub_080331FC();
        if (gUnk_03000DDC == 0) {
            if (gKeysPressed & 9) {
                if ((gUnk_03000B90.x20 & 3) || !gUnk_03001A30[0] || !gUnk_03001A30[1] || !gUnk_03001A30[2])
                    sub_08071990(0x20, 8, 0x10, 0x40, 0, 0x80, 0);
                st = 999999;
                gKeysPressed = 0;
            }
            st = sub_0802F7B8(&gUnk_03000E00, st) == 0;
            if (st) {
                if (gUnk_03000108 != -1)
                    sub_08071D9C(gUnk_03000108);
                if (!(gUnk_03000B90.x20 & 3) && gUnk_03001A30[0] && gUnk_03001A30[1] && gUnk_03001A30[2])
                    sub_08071990(0x29, 8, 0x10, 0x40, 0, 0x80, 0);
            } else if (gUnk_03000108 == -1 || sub_080721A8(gUnk_03000108)) {
                gUnk_03000108 = sub_08071990(0xC, 0xC, 0x10, 0x40, 0, 0x80, 0);
            }
        } else {
            if (sub_0802FC88())
                sub_080300CC(1);
            st = 1;
        }
    } else {
        gUnk_03000C14++;
    }
    sub_08030DA0(st);
    if (st == 0)
        goto end;
    gUnk_030009D8++;
    if (!sub_08030DE8())
        goto end;
    if (!(gKeysPressed & 9))
        goto end;
    gUnk_03000E00.e[gUnk_03000E00.x50->n - 1].x0 = gUnk_03000E00.e[gUnk_03000E00.x50->n - 1].x4;
    if (gUnk_03000108 != -1)
        sub_08071D9C(gUnk_03000108);
    sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
    gUnk_03000C1C = 1;
    if (gUnk_03000BB4 != 0) {
        sub_080070E8(8, 1);
    } else if ((m = gUnk_03000B80) == 2) {
        sub_080070E8(9, 1);
    } else if (m == 3) {
        sub_080070E8(9, 1);
    } else if (gUnk_03000B90.x20 & 4) {
        if (m == 0) {
            if (gUnk_03000B90.x12 < gUnk_08B2CA5C - 1) {
                if (sub_080148F0(gUnk_080788B0[gUnk_03000B90.x12 + 1])) {
                    sub_080070E8(8, 1);
                } else {
                    sub_080148A4(gUnk_080788B0[gUnk_03000B90.x12 + 1], 1);
                    sub_080070E8(0x20, 1);
                }
            } else {
                gUnk_03000B80 = 4;
                sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
                sub_0800F6EC(0, 0);
                gUnk_03000B58 = 0;
                gUnk_03000B74 = 0;
                sub_08004428(gUnk_03000B90.x00->x04);
                sub_0802D468(3, 0x2B, 0xD, 2);
                sub_080070E8(0x1E, 1);
            }
        } else if (m == 1) {
            if (gUnk_03000B90.x12 < gUnk_08B2CDF4 - 1) {
                if (sub_080148F0(gUnk_080788C8[gUnk_03000B90.x12 + 1])) {
                    sub_080070E8(8, 1);
                } else {
                    sub_080148A4(gUnk_080788C8[gUnk_03000B90.x12 + 1], 1);
                    sub_080070E8(0x20, 1);
                }
            } else {
                gUnk_03000B80 = 5;
                sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
                sub_0800F6EC(0, 1);
                gUnk_03000B58 = 0;
                gUnk_03000B74 = 1;
                sub_08004428(gUnk_03000B90.x00->x04);
                sub_0802D468(3, 0x2D, 0xD, 5);
                sub_080070E8(0x1E, 1);
            }
        } else {
            sub_080070E8(7, 1);
            gUnk_03000B58 = 0;
            gUnk_03000B74 = 0;
        }
    } else if (gUnk_03001A30[0] && gUnk_03001A30[1] && gUnk_03001A30[2]) {
        if (m == 0 && gUnk_03000B90.x12 == 0) {
            if (gUnk_03000B90.x10 == 1 && !sub_080148F0(0x100))
                sub_080070E8(0x16, 1);
            else if (sub_0802F5C0(gUnk_03000B54) & 1)
                sub_080070E8(0x17, 1);
            else
                sub_080070E8(0x16, 1);
        } else if (sub_0802F5C0(gUnk_03000B54) & 1) {
            sub_080070E8(0x17, 1);
        } else {
            sub_080070E8(0x16, 1);
        }
    } else if (gUnk_03000B90.x20 & 1) {
        sub_080070E8(0xC, 1);
    } else {
        sub_080070E8(8, 1);
    }
end:
    sub_08031C1C();
}
