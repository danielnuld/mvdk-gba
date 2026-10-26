#include "global.h"

struct St {
    u8 pad0;
    u8 state;
};

struct Sel {
    u8 pad[0xD];
    u8 kind[3];
    u8 pad10[6];
    u8 x16;
};

extern struct St *gUnk_030000F0;
extern struct Sel *gUnk_030000F4;
extern s16 gUnk_03000C04;
extern s16 gUnk_03000C0C;

void sub_08026568(void)
{
    if (gUnk_030000F0->state == 0) {
        u8 k = gUnk_030000F4->kind[gUnk_030000F4->x16];
        if (k == 0 || k == 3) {
            gUnk_03000C04 = 0x20;
        } else if (k == 2 || k == 5) {
            gUnk_03000C04 = -0x20;
        }
        gUnk_030000F0->state = 1;
    } else if (gUnk_030000F0->state == 1) {
        if (gUnk_030000F4->kind[gUnk_030000F4->x16] > 2) {
            if (gUnk_03000C0C > 0x50) {
                gUnk_03000C0C -= 6;
            } else {
                gUnk_030000F0->state = 2;
            }
        } else {
            if (gUnk_03000C0C > 0x2a) {
                gUnk_03000C0C -= 6;
            } else {
                gUnk_030000F0->state = 2;
            }
        }
    } else if (gUnk_030000F0->state == 2) {
        if (gUnk_03000C0C <= 0x7f) {
            gUnk_03000C0C += 6;
        } else {
            if (gUnk_030000F4->x16 <= 8) {
                gUnk_030000F4->x16++;
            }
            gUnk_030000F0->state = 0;
        }
    }
}
