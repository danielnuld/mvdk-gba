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
extern u8 gUnk_03001BA0;
extern u16 gUnk_030012F8;
extern u32 *gUnk_03000B90;
extern struct Hdr gUnk_08B2CA5C;

u8 sub_0800FA04(u8 a, u8 b, u8 c);
u8 sub_0800FE2C(u8 a, u8 b, u8 c, u8 *d);
u8 sub_080103C8(u8 a, u8 b);
u32 sub_08034004(void);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_0800F6EC(s32 a, s32 b);
void sub_0800F638(s32 a, s32 b);
void sub_08004428(u32 a);
void sub_080070E8(u32 a, u32 b);
void sub_08016260(void);
void sub_080161AC(void);

void sub_0801562C(void)
{
    u16 k40;
    u16 k200;
    u16 k10;
    u16 k20;
    u32 r;
    u8 out;

    if ((k40 = gKeysPressed & 0x40) != 0) {
        if (gUnk_03000BD8 <= 7) {
            gUnk_03000082 = 1;
            sub_08071990(0xB2, 8, 0x10, 0x40, 0, 0x80, 0);
        } else {
            *(u8 *)&gUnk_03000BD8 -= 8;
            sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
        }
    } else if (gKeysPressed & 0x80) {
        if (gUnk_03000BD8 <= 7) {
            if (gUnk_03000BD8 == 6) {
                if (sub_0800FE2C(gUnk_03000B80, gUnk_03000BD4, 7, &out)) {
                    *(u8 *)&gUnk_03000BD8 += 8;
                    sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
                } else {
                    sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
                }
            } else {
                if (sub_0800FA04(gUnk_03000B80, gUnk_03000BD4, (gUnk_03000BD8 + 8) >> 1)) {
                    *(u8 *)&gUnk_03000BD8 += 8;
                    sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
                } else {
                    sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
                }
            }
        } else {
            sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
        }
    } else if (gKeysPressed & 0x100) {
        sub_08016260();
    } else if ((k200 = gKeysPressed & 0x200) != 0) {
        sub_080161AC();
    } else if ((k10 = gKeysPressed & 0x10) != 0) {
        if (gUnk_03000BD8 <= 0xA) {
            if (sub_0800FA04(gUnk_03000B80, gUnk_03000BD4, (gUnk_03000BD8 + 2) >> 1)) {
                *(u8 *)&gUnk_03000BD8 += 2;
                sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
            } else {
                sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
            }
        } else if ((u32)gUnk_03000BD8 < gUnk_08B2CA5C.x4[gUnk_03000BD4].x0 - 1) {
            if (gUnk_03000BD8 <= 0xB) {
                if (sub_0800FA04(gUnk_03000B80, gUnk_03000BD4, 7)) {
                    *(u8 *)&gUnk_03000BD8 += 1;
                    sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
                }
                if (sub_0800FA04(gUnk_03000B80, gUnk_03000BD4 + 1, 0)) {
                    *(u8 *)&gUnk_03000BD8 += 2;
                    sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
                } else {
                    sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
                }
            } else {
                if (sub_0800FE2C(gUnk_03000B80, gUnk_03000BD4, 7, &out)) {
                    *(u8 *)&gUnk_03000BD8 += 2;
                    sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
                } else {
                    sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
                }
            }
        } else {
            gUnk_03000BD8 = 0;
            sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
        }
    } else if ((k20 = gKeysPressed & 0x20) != 0) {
        if (gUnk_03000BD8 > 0) {
            if (sub_0800FA04(gUnk_03000B80, gUnk_03000BD4, (gUnk_03000BD8 - 1) >> 1)) {
                *(u8 *)&gUnk_03000BD8 -= 2;
                sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
            } else {
                sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
            }
        } else {
            if (sub_0800FA04(gUnk_03000B80, gUnk_03000BD4, 7)) {
                gUnk_03000BD8 = 0xE;
                sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
            } else {
                sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
            }
        }
    } else {
        r = (u8)sub_08034004();
        if (r != 0) {
            if (gUnk_03000BD4 == 0) {
                sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
                if (gUnk_03000BD8 <= 0xD) {
                    gUnk_03000B80 = 0;
                    gUnk_03000B74 = gUnk_03000BD8;
                    gUnk_03000B58 = gUnk_03000BD4;
                    sub_0800F638(gUnk_03000BD4, (gUnk_03000BD8 + 1) >> 1);
                    sub_08004428(gUnk_03000B90[1]);
                    sub_080070E8(5, 1);
                    gUnk_030012F8 = 0;
                } else {
                    gUnk_03000B80 = 0;
                    gUnk_03000BD8 = gUnk_03000BD8 - 1;
                    gUnk_03000B74 = gUnk_03000BD8;
                    gUnk_03000B58 = gUnk_03000BD4;
                    sub_0800F6EC(gUnk_03000BD4, gUnk_03000BD8);
                    sub_08004428(gUnk_03000B90[1]);
                    sub_080070E8(0xD, 1);
                }
            } else {
                if (sub_080103C8(gUnk_03000B80, gUnk_03000BD4 - 1)) {
                    sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
                    if (gUnk_03000BD8 <= 0xD) {
                        gUnk_03000B80 = 0;
                        gUnk_03000B74 = gUnk_03000BD8;
                        gUnk_03000B58 = gUnk_03000BD4;
                        sub_0800F638(gUnk_03000BD4, (gUnk_03000BD8 + 1) >> 1);
                        sub_08004428(gUnk_03000B90[1]);
                        sub_080070E8(5, 1);
                        gUnk_030012F8 = 0;
                    } else {
                        gUnk_03001BA0 = 0;
                        gUnk_03000B80 = 0;
                        gUnk_03000BD8 = gUnk_03000BD8 - 1;
                        gUnk_03000B74 = gUnk_03000BD8;
                        gUnk_03000B58 = gUnk_03000BD4;
                        sub_0800F6EC(gUnk_03000BD4, gUnk_03000BD8);
                        sub_08004428(gUnk_03000B90[1]);
                        sub_080070E8(0xD, 1);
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
