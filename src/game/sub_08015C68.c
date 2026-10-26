#include "global.h"

struct Tbl {
    u32 x0;
    u32 x4;
    u32 x8;
};
struct Hdr {
    u32 x0;
    struct Tbl *x4;
};

extern u16 gKeysPressed;
extern s8 gUnk_03000BD8;
extern s8 gUnk_03000BD4;
extern u8 gUnk_03000B80;
extern u8 gUnk_03000082;
extern u8 gUnk_03000B74;
extern u8 gUnk_03000B58;
extern u32 *gUnk_03000B90;
extern struct Hdr gUnk_08B2CDF4;

u8 sub_0800FA04(u8 a, u8 b, u8 c);
u32 sub_08034004(void);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_0800F6EC(s32 a, s32 b);
void sub_08004428(u32 a);
void sub_080070E8(u32 a, u32 b);
void sub_08016654(void);
void sub_080163F4(void);

void sub_08015C68(void)
{
    u16 k40;
    u16 k80;
    u16 k10;
    u16 k200;
    u32 r;

    if ((k40 = gKeysPressed & 0x40) != 0) {
        if (gUnk_03000BD8 <= 2) {
            gUnk_03000082 = 3;
            sub_08071990(0xB2, 8, 0x10, 0x40, 0, 0x80, 0);
        } else {
            if (gUnk_03000BD8 == 6) {
                *(u8 *)&gUnk_03000BD8 -= 4;
            } else {
                *(u8 *)&gUnk_03000BD8 -= 3;
            }
            sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
        }
    } else if ((k80 = gKeysPressed & 0x80) != 0) {
        u8 v = *(u8 *)&gUnk_03000BD8;
        if (gUnk_03000BD8 <= 2) {
            if (sub_0800FA04(gUnk_03000B80, gUnk_03000BD4 - 1, v + 3)) {
                gUnk_03000BD8 += 3;
                sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
            } else {
                sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
            }
        } else {
            sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
        }
    } else if ((k10 = gKeysPressed & 0x10) != 0) {
        if ((u32)gUnk_03000BD8 < gUnk_08B2CDF4.x4[gUnk_03000BD4 - 1].x0 - 1) {
            if (sub_0800FA04(gUnk_03000B80, gUnk_03000BD4 - 1, gUnk_03000BD8 + 1)) {
                gUnk_03000BD8 += 1;
                sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
            } else {
                sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
            }
        } else {
            gUnk_03000BD8 = 0;
            sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
        }
    } else if (gKeysPressed & 0x20) {
        u8 v = *(u8 *)&gUnk_03000BD8;
        if (gUnk_03000BD8 > 0) {
            if (sub_0800FA04(gUnk_03000B80, gUnk_03000BD4 - 1, v - 1)) {
                gUnk_03000BD8 -= 1;
                sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
            } else {
                sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
            }
        } else {
            if (sub_0800FA04(gUnk_03000B80, gUnk_03000BD4 - 1, 6)) {
                gUnk_03000BD8 = 6;
                sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
            } else {
                sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
            }
        }
    } else if (gKeysPressed & 0x100) {
        sub_08016654();
    } else if ((k200 = gKeysPressed & 0x200) != 0) {
        sub_080163F4();
    } else {
        r = (u8)sub_08034004();
        if (r != 0) {
            if (gUnk_03000BD4 == 1) {
                gUnk_03000B80 = 1;
                sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
                gUnk_03000B74 = gUnk_03000BD8;
                gUnk_03000B58 = gUnk_03000BD4 - 1;
                sub_0800F6EC(gUnk_03000BD4 - 1, gUnk_03000BD8);
                sub_08004428(gUnk_03000B90[1]);
                sub_080070E8(0xD, 1);
            } else {
                if (sub_0800FA04(gUnk_03000B80, gUnk_03000BD4 - 1, gUnk_03000BD8)) {
                    gUnk_03000B80 = 1;
                    sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
                    gUnk_03000B74 = gUnk_03000BD8;
                    gUnk_03000B58 = gUnk_03000BD4 - 1;
                    sub_0800F6EC(gUnk_03000BD4 - 1, gUnk_03000BD8);
                    sub_08004428(gUnk_03000B90[1]);
                    sub_080070E8(0xD, 1);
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
