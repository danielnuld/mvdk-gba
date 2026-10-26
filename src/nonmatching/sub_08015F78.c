/* NONMATCHING: control-flow shape close; fail-path merge and register assignment (r6/r7, early ldrb of counter) differ */
#include "global.h"

extern u16 gKeysPressed;
extern s8 gUnk_03000081;
extern u8 gUnk_03000080;
extern u8 gUnk_03000082;
extern u8 gUnk_03000083;
extern u8 gUnk_03000B58;
extern u8 gUnk_03000B74;
extern u8 gUnk_03000B80;
extern s8 gUnk_03000BD4;
extern u8 gUnk_03000BD8;
struct S4 { u32 x0; u32 x4; };
extern struct S4 *gUnk_03000B90;

s32 sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
u8 sub_0800FA04(u8 a, u8 b, u8 c);
u32 sub_0801B258(void);
void sub_0800F6EC(s32 a, u32 b);
void sub_08004428(u32 a);
void sub_080070E8(u32 a, u32 b);
void sub_080150F0(u32 a);

void sub_08015F78(void)
{
    u32 r4;
    u32 r2;
    u32 r;
    u8 v;

    if (gKeysPressed & 0x80) {
        r = 0;
        if (gUnk_03000081 <= 6 && gUnk_03000081 != 0
         && (r = sub_0800FA04(gUnk_03000B80, gUnk_03000081 - 1, 0)) != 0) {
            gUnk_03000080 = gUnk_03000BD8 = 0;
            if (gUnk_03000BD4 == gUnk_03000081) {
                gUnk_03000082 = 2;
                sub_08071990(0xB2, 8, 0x10, 0x40, 0, 0x80, 0);
            } else {
                gUnk_03000BD4 = gUnk_03000081;
                gUnk_03000BD8 = 0;
                v = 4;
                gUnk_03000083 = v;
                *(volatile u16 *)0x04000000 = 0x1F40;
                sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
            }
        } else {
            sub_08071990(0x1B, 8, 0x10, 0x40, r, 0x80, r);
        }
    } else {
        r4 = sub_0801B258();
        if (r4 != 0)
            return;
        if ((r2 = gKeysPressed & 9) == 0) {
            if (gKeysPressed & 2) {
                sub_08071990(0x16, 8, 0x10, 0x40, r2, 0x80, r2);
                sub_080070E8(3, 1);
            }
            return;
        }
        if (gUnk_03000081 > 6) {
            gUnk_03000B80 = 5;
            sub_08071990(0x23, 8, 0x10, 0x40, r4, 0x80, r4);
            sub_0800F6EC(0, 1);
            gUnk_03000B74 = 1;
            gUnk_03000B58 = r4;
            sub_08004428(gUnk_03000B90->x4);
            sub_080070E8(0xD, 1);
            return;
        }
        if (gUnk_03000081 == 0) {
            gUnk_03000082 = 1;
            gUnk_03000BD4 = gUnk_03000081 = 7;
            gUnk_03000080 = gUnk_03000BD8 = r4;
            v = 9;
            gUnk_03000083 = v;
            *(volatile u16 *)0x04000000 = 0x1F40;
            sub_080150F0(5);
            sub_08071990(0xB7, 8, 0x10, 0x40, r4, 0x80, r4);
            return;
        }
        r = sub_0800FA04(gUnk_03000B80, gUnk_03000081 - 1, gUnk_03000080);
        if (r != 0) {
            if (gUnk_03000BD4 == gUnk_03000081) {
                gUnk_03000082 = 2;
                sub_08071990(0x18, 8, 0x10, 0x40, r4, 0x80, r4);
            } else {
                gUnk_03000BD4 = gUnk_03000081 - 1;
                gUnk_03000BD8 = r4;
                v = 4;
                gUnk_03000083 = v;
                *(volatile u16 *)0x04000000 = 0x1F40;
                sub_08071990(0x23, 8, 0x10, 0x40, r4, 0x80, r4);
            }
        } else {
            sub_08071990(0x1B, 8, 0x10, 0x40, r, 0x80, r);
        }
    }
}
