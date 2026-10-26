#include "global.h"

struct Menu {
    u32 x00;
    u8 x04;
    u8 x05;
    u8 x06;
    u8 x07;
};

extern u8 gUnk_03000DCC;
extern u8 gUnk_03000C28;
extern struct Menu gUnk_030001A0;
extern u32 gUnk_03000B54;
extern u32 gUnk_030009C8;
extern u16 gKeysPressed;
extern u8 gUnk_03000B58;
extern u8 gUnk_08B30768[];

void sub_08029EB4(void);
void sub_08029C20(void);
void sub_0805739C(u32);
void sub_0802BE50(void);
void sub_080331FC(void);
void sub_080070E8(u32, u32);
u32 sub_080148F0(u32);
void sub_080148A4(u32, u32);
u32 sub_08014BB4(void);
void sub_080082C8(void);
void sub_0801B310(void);

static inline void set(u8 a, u8 b, u8 c, u8 d)
{
    gUnk_030001A0.x04 = a;
    gUnk_030001A0.x05 = b;
    gUnk_030001A0.x06 = c;
    gUnk_030001A0.x07 = d;
    switch (d) {
    case 4: gUnk_030001A0.x00 = (u32)gUnk_08B30768; break;
    }
}

void sub_0802D208(void)
{
    s32 t;

    if (gUnk_03000DCC != 0) {
        sub_08029EB4();
        if (gUnk_03000C28 == 0)
            gUnk_03000DCC = 0;
    } else {
        sub_08029C20();
    }
    sub_0805739C(gUnk_030001A0.x00);
    sub_0802BE50();
    sub_080331FC();
    t = ++gUnk_03000B54;
    if (gUnk_030009C8 == 4) {
        if (gUnk_030001A0.x04 & 1) {
            if (gKeysPressed & 0xA)
                sub_080070E8(gUnk_030001A0.x06, 1);
        }
        if (!(gUnk_030001A0.x04 & 2))
            sub_080070E8(gUnk_030001A0.x06, 1);
    } else {
        u8 st = gUnk_030001A0.x07;

        if (st == 3) {
            if ((gUnk_030001A0.x04 & 1) && t > 0xB4 && (gKeysPressed & 0xA)) {
                set(3, 0x2C, 8, 4);
                sub_080070E8(0x1E, 1);
            }
            if (gUnk_030001A0.x04 & 2)
                goto L452;
            set(3, 0x2C, 8, 4);
            sub_080070E8(0x1E, 1);
            goto L452;
        } else if (st == 4) {
            if ((gUnk_030001A0.x04 & 1) && t > 0xB4 && (gKeysPressed & 0xA)) {
                if (sub_080148F0(0x400000) != 0) {
                    sub_080070E8(8, 1);
                } else {
                    sub_080148A4(0x400000, 1);
                    sub_080070E8(0x20, 1);
                }
            }
            if (gUnk_030001A0.x04 & 2)
                goto L452;
            if (sub_080148F0(0x400000) != 0) {
                sub_080070E8(8, 1);
            } else {
                sub_080148A4(0x400000, 1);
                sub_080070E8(0x20, 1);
            }
            goto L452;
        } else if (st == 1) {
            if ((gUnk_030001A0.x04 & 1) && t > 0xB4 && (gKeysPressed & 0xA)) {
                u32 v = sub_08014BB4();

                if (v != 0) {
                    sub_080070E8(8, 1);
                } else {
                    gUnk_03000B58 = v;
                    sub_080148A4(0x1000000, 1);
                    sub_080070E8(0x20, 1);
                }
            }
            if (gUnk_030001A0.x04 & 2)
                goto L452;
            {
                u32 v = sub_08014BB4();

                if (v != 0) {
                    sub_080070E8(8, 1);
                } else {
                    gUnk_03000B58 = v;
                    sub_080148A4(0x1000000, 1);
                    sub_080070E8(0x20, 1);
                }
            }
            goto L452;
        } else if (st == 0) {
            if ((gUnk_030001A0.x04 & 1) && t > 5) {
                if (gKeysPressed & 0xA)
                    sub_080070E8(gUnk_030001A0.x06, 1);
            }
            if (gUnk_030001A0.x04 & 2)
                goto L452;
            sub_080070E8(gUnk_030001A0.x06, 1);
        } else {
            if ((gUnk_030001A0.x04 & 1) && t > 0xB4 && (gKeysPressed & 0xA))
                sub_080070E8(gUnk_030001A0.x06, 1);
            if (!(gUnk_030001A0.x04 & 2))
                sub_080070E8(gUnk_030001A0.x06, 1);
        }
    }
L452:
    sub_080082C8();
    sub_0801B310();
}
