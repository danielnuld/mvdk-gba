#include "global.h"

extern u16 gKeysPressed;
extern s8 gUnk_03000081;
extern s8 gUnk_03000BD4;
extern u8 gUnk_03000B80;
extern u8 gUnk_03000080;
extern u8 gUnk_03000BD8;
extern u8 gUnk_03000082;
extern u8 gUnk_03000083;
extern u8 gUnk_03000B58;
extern u8 gUnk_03000B74;
extern u32 *gUnk_03000B90;

u8 sub_0800FA04(u8 a, u8 b, u8 c);
u32 sub_0801B224(void);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_0800F6EC(u32 a, u32 b);
void sub_08004428(u32 a);
void sub_080070E8(u32 a, u32 b);
void sub_080150F0(u32 a);

void sub_08015A54(void)
{
    u32 r;
    u32 m;
    if (gKeysPressed & 0x80) {
        if (gUnk_03000081 > 5) {
            sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
        } else {
            if (sub_0800FA04(gUnk_03000B80, *(u8 *)&gUnk_03000081, 0)) {
                gUnk_03000080 = gUnk_03000BD8 = 0;
                if (gUnk_03000BD4 == gUnk_03000081) {
                    gUnk_03000082 = 0;
                    sub_08071990(0xB2, 8, 0x10, 0x40, 0, 0x80, 0);
                } else {
                    gUnk_03000BD4 = *(u8 *)&gUnk_03000081;
                    gUnk_03000BD8 = 0;
                    { u32 one = 1; gUnk_03000083 = one; }
                    *(volatile u16 *)0x04000000 = 0x1F40;
                    sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
                }
            } else {
                sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
            }
        }
    } else {
        r = sub_0801B224();
        if (r == 0) {
            m = gKeysPressed & 9;
            if (m != 0) {
                if (gUnk_03000081 == 6) {
                    gUnk_03000B80 = 4;
                    sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
                    sub_0800F6EC(0, 0);
                    gUnk_03000B58 = 0;
                    gUnk_03000B74 = 0;
                    sub_08004428(gUnk_03000B90[1]);
                    sub_080070E8(0xD, 1);
                } else if (gUnk_03000081 == 7) {
                    gUnk_03000082 = 3;
                    gUnk_03000BD4 = gUnk_03000081 = 0;
                    gUnk_03000BD8 = gUnk_03000080 = 0;
                    gUnk_03000083 = 7;
                    *(volatile u16 *)0x04000000 = 0x1F40;
                    sub_080150F0(4);
                    sub_08071990(0xB7, 8, 0x10, 0x40, 0, 0x80, 0);
                } else {
                    if (sub_0800FA04(gUnk_03000B80, *(u8 *)&gUnk_03000081, gUnk_03000080)) {
                        if (gUnk_03000BD4 == gUnk_03000081) {
                            gUnk_03000082 = 0;
                            sub_08071990(0x18, 8, 0x10, 0x40, 0, 0x80, 0);
                        } else {
                            gUnk_03000BD4 = *(u8 *)&gUnk_03000081;
                            gUnk_03000BD8 = 0;
                            { u32 one = 1; gUnk_03000083 = one; }
                            *(volatile u16 *)0x04000000 = 0x1F40;
                            sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
                        }
                    } else {
                        sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
                    }
                }
            } else if (gKeysPressed & 2) {
                sub_08071990(0x16, 8, 0x10, 0x40, 0, 0x80, 0);
                sub_080070E8(3, 1);
            }
        }
    }
}
