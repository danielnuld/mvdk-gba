/* NONMATCHING: logic complete (cursor movement, 4 directions); layout and registers differ: vertical fail/success arm order, A pointer alias kept in sb instead of r7, sl vs ip */
#include "global.h"

struct Cursor {
    s32 x;
    s32 y;
};

extern u8 gUnk_03000A10[];
extern u16 gKeysHeld;
extern u16 gKeysPressed;
extern u32 gUnk_030019A0;
extern u8 gUnk_03000B78;
extern s16 gUnk_03001720;
extern s16 gUnk_0300170C;
extern s16 gUnk_030012A0;
extern struct Cursor gUnk_030008C8;
extern u8 gUnk_03000B80;

void sub_08040F9C(void);
void sub_08033FAC(s32 x, s32 y);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_08071E14(u32 a);

#define BLOCKED(flag)                                                  \
    {                                                                  \
        gUnk_03000A10[0x37] = (flag);                                  \
        if (gUnk_03000A10[0x38] == 0)                                  \
            sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);             \
        gUnk_03000A10[0x38] = gUnk_03000A10[0x37];                     \
    }

#define BLOCKEDV(flag)                                                 \
    {                                                                  \
        gUnk_03000A10[0x37] |= (flag);                                 \
        if (gUnk_03000A10[0x38] == 0)                                  \
            sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);             \
        gUnk_03000A10[0x38] = gUnk_03000A10[0x37];                     \
    }

u32 sub_0800C5A4(void)
{
    u8 flags = 0;

    gUnk_03000A10[0x39] = 1;
    gUnk_03000A10[0x35] ^= 1;
    gUnk_03000A10[0x31] = (gUnk_03000A10[0x31] + 1) & 0x1F;
    if ((gKeysHeld & 0xA) && (gUnk_030019A0 & 0x40000000)) {
        gUnk_03000B78 = 0;
        gUnk_030019A0 &= ~0x40000000;
        sub_08040F9C();
        if (gUnk_03000A10[0x34])
            gUnk_03000A10[0xB6] = 1;
        return 2;
    }
    if ((gKeysHeld & 0x300) != 0x300)
        gUnk_030019A0 |= 0x40000000;
    gUnk_03000A10[0x37] = 0;
    if (gUnk_03001720 > 0xF0) {
        if ((gKeysPressed & 0x20) || (gKeysHeld & 0x20)) {
            flags |= 1;
            if (gUnk_03000A10[0x35]) {
                s32 t, v;
                t = gUnk_030008C8.x;
                gUnk_030008C8.x = t - 1;
                v = gUnk_030008C8.x * 8 - 0x78;
                if (v < 0 || (s8)gUnk_03000B80 == 5) {
                    flags &= ~1;
                    gUnk_030008C8.x = t;
                    BLOCKED(4);
                } else {
                    sub_08033FAC((v << 17) >> 16, (gUnk_030008C8.y << 20) + -0xA00000 >> 16);
                    gUnk_030008C8.x = ((gUnk_030012A0 >> 1) + 0x78) >> 3;
                    gUnk_03000A10[0x34] = 1;
                }
            } else {
                gUnk_030008C8.x--;
                if (gUnk_030008C8.x * 8 - 0x78 < 0 || (s8)gUnk_03000B80 == 5) {
                    flags &= ~1;
                    BLOCKED(4);
                }
                gUnk_030008C8.x++;
            }
        } else if ((gKeysPressed & 0x10) || (gKeysHeld & 0x10)) {
            flags |= 1;
            if (gUnk_03000A10[0x35]) {
                s32 t, v;
                t = gUnk_030008C8.x;
                gUnk_030008C8.x = t + 1;
                v = gUnk_030008C8.x * 8;
                if (v + 0x78 > gUnk_03001720 || (s8)gUnk_03000B80 == 5) {
                    flags &= ~1;
                    gUnk_030008C8.x = t;
                    BLOCKED(8);
                } else {
                    sub_08033FAC(((v - 0x78) << 17) >> 16, (gUnk_030008C8.y << 20) + -0xA00000 >> 16);
                    gUnk_030008C8.x = ((gUnk_030012A0 >> 1) + 0x78) >> 3;
                    gUnk_03000A10[0x34] = 1;
                }
            } else {
                gUnk_030008C8.x++;
                if (gUnk_030008C8.x * 8 + 0x78 > gUnk_03001720 || (s8)gUnk_03000B80 == 5) {
                    flags &= ~1;
                    BLOCKED(8);
                }
                gUnk_030008C8.x--;
            }
        }
    }
    if (gUnk_0300170C > 0xA0 && (s8)gUnk_03000B80 != 5) {
        if ((gKeysPressed & 0x40) || (gKeysHeld & 0x40)) {
            flags |= 2;
            flags = (u8)flags;
            if (gUnk_03000A10[0x35]) {
                s32 t, v;
                t = gUnk_030008C8.y;
                gUnk_030008C8.y = t - 1;
                v = gUnk_030008C8.y * 8 - 0x50;
                if (v < 0) {
                    flags &= ~2;
                    gUnk_030008C8.y = t;
                    BLOCKEDV(1);
                } else {
                    sub_08033FAC((gUnk_030008C8.x << 20) + -0xF00000 >> 16, (v << 17) >> 16);
                    gUnk_03000A10[0x34] = 1;
                }
            } else {
                gUnk_030008C8.y--;
                if (gUnk_030008C8.y * 8 - 0x50 < 0) {
                    flags &= ~2;
                    BLOCKEDV(1);
                }
                gUnk_030008C8.y++;
            }
        } else if ((gKeysPressed & 0x80) || (gKeysHeld & 0x80)) {
            flags |= 2;
            flags = (u8)flags;
            if (gUnk_03000A10[0x35]) {
                s32 t, v;
                t = gUnk_030008C8.y;
                gUnk_030008C8.y = t + 1;
                v = gUnk_030008C8.y * 8;
                if (v + 0x50 > gUnk_0300170C) {
                    flags &= ~2;
                    gUnk_030008C8.y = t;
                    BLOCKEDV(2);
                } else {
                    sub_08033FAC((gUnk_030008C8.x << 20) + -0xF00000 >> 16, ((v - 0x50) << 17) >> 16);
                    gUnk_03000A10[0x34] = 1;
                }
            } else {
                gUnk_030008C8.y++;
                if (gUnk_030008C8.y * 8 + 0x50 > gUnk_0300170C) {
                    flags &= ~2;
                    BLOCKEDV(2);
                }
                gUnk_030008C8.y--;
            }
        }
    }
    if (flags) {
        if (gUnk_03000A10[0x36] == 0) {
            sub_08071990(0x40, 0xC, 1, 0x40, 0, 0x80, 0);
            gUnk_03000A10[0x36] = 1;
        }
    } else {
        if (gUnk_03000A10[0x36] == 1)
            sub_08071E14(0x40);
        gUnk_03000A10[0x36] = flags;
    }
    if (gUnk_03000A10[0x37] == 0) {
        gUnk_03000A10[0x37] = 0;
        gUnk_03000A10[0x38] = 0;
    }
    return 1;
}
