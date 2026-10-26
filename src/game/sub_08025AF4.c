#include "global.h"

struct A {
    u8 x00, x01, x02, x03;
};

struct B {
    u16 x00;
    u8 pad[0x26];
    u16 x28;
};

struct E {
    u8 x00, x01, x02, x03, x04, x05, x06, x07;
};

struct V {
    u8 pad[0x108];
    u16 *x108[0x18];
};

extern struct A *gUnk_030000E8;
extern struct A *gUnk_030000EC;
extern struct B *gUnk_030000F4;
extern struct E *gUnk_030000F8;
extern struct V *gUnk_030000E4;
extern struct { u8 pad[0x44]; u16 *x44; } gUnk_0886022C;
extern u16 gKeysPressed;

void sub_080064D4(s32 *pos, void *h, u16 *dst, s32 a);
void sub_080065F4(s32 *p, s32 w, s32 h, u16 *base, s32 unused, u16 val);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

#define EC gUnk_030000EC
#define E8 gUnk_030000E8
#define E4 gUnk_030000E4
#define G gUnk_030000F8
#define X44 gUnk_0886022C.x44

void sub_08025AF4(void)
{
    s32 pos[2];
    if (EC->x00 == 0 && gUnk_030000F4->x28 < gUnk_030000F4->x00 - 6) {
        pos[0] = EC->x03;
        pos[1] = 0xD;
        sub_080064D4(pos, E4->x108[14], X44, 5);
        if (gKeysPressed & 1) {
            sub_08071990(0x9F, 8, 0x10, 0x40, 0, 0x80, 0);
            EC->x02 = 2;
            EC->x00 = 1;
            pos[0] = EC->x03;
            pos[1] = 0xD;
            sub_080065F4(pos, E4->x108[14][0], E4->x108[14][1], X44, 5, 0);
            sub_080064D4(pos, E4->x108[EC->x01 + 0xF], X44, 5);
        } else if (gKeysPressed & 0x20) {
            if (EC->x03 != 5) {
                pos[0] = EC->x03;
                pos[1] = 0xD;
                sub_080065F4(pos, E4->x108[14][0], E4->x108[14][1], X44, 5, 0);
                EC->x03 = 5;
                pos[0] = EC->x03;
                sub_080064D4(pos, E4->x108[14], X44, 5);
            }
        } else if (gKeysPressed & 0x10) {
            if (EC->x03 != 0xE) {
                pos[0] = EC->x03;
                pos[1] = 0xD;
                sub_080065F4(pos, E4->x108[14][0], E4->x108[14][1], X44, 5, 0);
                EC->x03 = 0xE;
                pos[0] = EC->x03;
                sub_080064D4(pos, E4->x108[14], X44, 5);
            }
        }
    } else if (EC->x00 != 0) {
        EC->x02--;
        if (EC->x03 == 5) {
            if (G[E8->x01].x03 != 0x58)
                G[E8->x01].x03 += 0x18;
            if (G[E8->x02].x03 == 0x10) {
                u8 t;
                EC->x00 = 0;
                EC->x02 = 2;
                EC->x01 = 0;
                t = E8->x01;
                E8->x01 = E8->x02;
                E8->x02 = t;
                pos[0] = EC->x03;
                pos[1] = 0xD;
                sub_080065F4(pos, E4->x108[EC->x01 + 0xE][0], E4->x108[EC->x01 + 0xE][1], X44, 5, 0);
                sub_080064D4(pos, E4->x108[14], X44, 5);
            } else {
                G[E8->x02].x03 -= 0x18;
            }
        } else if (EC->x03 == 0xE) {
            if (G[E8->x02].x03 != 0xA0)
                G[E8->x02].x03 += 0x18;
            if (G[E8->x03].x03 != 0x58) {
                G[E8->x03].x03 -= 0x18;
            } else {
                u8 t;
                EC->x00 = 0;
                EC->x02 = 2;
                EC->x01 = 0;
                t = E8->x02;
                E8->x02 = E8->x03;
                E8->x03 = t;
                pos[0] = EC->x03;
                pos[1] = 0xD;
                sub_080065F4(pos, E4->x108[EC->x01 + 0xE][0], E4->x108[EC->x01 + 0xE][1], X44, 5, 0);
                sub_080064D4(pos, E4->x108[14], X44, 5);
            }
        }
        if (EC->x01 < 2 && EC->x02 == 0) {
            EC->x02 = 2;
            pos[0] = EC->x03;
            pos[1] = 0xD;
            sub_080065F4(pos, E4->x108[EC->x01 + 0xF][0], E4->x108[EC->x01 + 0xF][1], X44, 5, 0);
            EC->x01++;
            sub_080064D4(pos, E4->x108[EC->x01 + 0xF], X44, 5);
        } else if ((*(u32 *)EC & 0xFFFF00) == 0x200) {
            EC->x02 = 2;
            pos[0] = EC->x03;
            pos[1] = 0xD;
            sub_080065F4(pos, E4->x108[EC->x01 + 0xE][0], E4->x108[EC->x01 + 0xE][1], X44, 5, 0);
            sub_080064D4(pos, E4->x108[14], X44, 5);
        }
    }
}
