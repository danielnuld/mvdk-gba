#include "global.h"

extern u16 gKeysPressed;
extern s8 gUnk_03000B58;
extern s8 gUnk_03000B74;
extern s8 gUnk_03000B80;
extern u8 gUnk_03000BBC;
extern u32 *gUnk_03000B90;

u8 sub_08014C6C(void);
u8 sub_08014BD0(void);
u8 sub_08014C18(u8 i);
u8 sub_08014CD4(void);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_0800F6EC(s32 a, u32 b);
u8 sub_08014A34(void);
void sub_08004428(u32 a);
void sub_080070E8(u32 a, u32 b);

void sub_080356B8(void)
{
    u8 n = sub_08014C6C();
    u8 n2 = n;

    if (gKeysPressed & 0x20) {
        if (gUnk_03000B58 > 0) {
            if (n > gUnk_03000B58 + 5) {
                gUnk_03000B58--;
                sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
            } else {
                sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
            }
        } else {
            gUnk_03000B80 = 2;
            gUnk_03000B58 = 5;
            sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
        }
    } else if (gKeysPressed & 0x10) {
        if (gUnk_03000B58 <= 4) {
            if (gUnk_03000B58 > 2) {
                if (sub_08014CD4()) {
                    gUnk_03000B58++;
                    sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
                } else {
                    sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
                }
            } else if (n > gUnk_03000B58 + 7) {
                gUnk_03000B58++;
                sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
            } else {
                sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
            }
        } else {
            sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
        }
    } else if (gKeysPressed & 0x40) {
        if (gUnk_03000B58 - 4 >= 0) {
            if (n2 > gUnk_03000B58 + 2) {
                gUnk_03000B58 -= 4;
                sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
            } else {
                sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
            }
        } else {
            gUnk_03000B80 = 2;
            gUnk_03000B58 += 2;
            sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
        }
    } else if (gKeysPressed & 0x80) {
        if (gUnk_03000B58 <= 1) {
            if (sub_08014CD4()) {
                gUnk_03000B58 += 4;
                sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
            } else {
                sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
            }
        } else {
            sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
        }
    } else if (gKeysPressed & 9) {
        if (sub_08014BD0() && sub_08014C18(gUnk_03000B58 + 6)) {
            sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
            gUnk_03000B80 = 3;
            gUnk_03000B74 = 0;
            sub_0800F6EC(gUnk_03000B58, 0);
            gUnk_03000BBC = sub_08014A34();
            sub_08004428(gUnk_03000B90[1]);
            sub_080070E8(0xD, 1);
        } else {
            sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
        }
    } else if (gKeysPressed & 2) {
        sub_08071990(0x16, 8, 0x10, 0x40, 0, 0x80, 0);
        gUnk_03000B80 = 3;
        gUnk_03000B74 = 0;
        sub_080070E8(3, 1);
    }
}
