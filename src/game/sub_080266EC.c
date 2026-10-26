#include "global.h"

struct St {
    u8 pad0[2];
    u8 x2;
};

struct Sel {
    u8 pad0[0x17];
    u8 x17;
    u8 pad18[0x10];
    u16 x28;
};

struct Frame {
    u8 pad[5];
    u8 x5;
    u8 pad6[2];
};

extern struct St *gUnk_030000F0;
extern struct Sel *gUnk_030000F4;
extern u8 *gUnk_030000E8;
extern struct Frame *gUnk_030000F8;
extern s16 gUnk_03000C0C;
extern u32 gUnk_03000C10;
extern u32 gUnk_03000C08;
extern u32 gUnk_080798E8[];
extern u32 gUnk_08079938[];

void sub_08026568(void);

void sub_080266EC(void)
{
    if (gUnk_03000C0C > 0x2A) {
        gUnk_03000C0C -= 6;
    } else {
        if (gUnk_03000C0C > 10) {
            gUnk_03000C0C -= 6;
        }
        if (gUnk_030000E8[9] <= 3) {
            if (gUnk_030000E8[0xB] == 0) {
                gUnk_030000E8[9]++;
                gUnk_030000E8[0xB] = 5;
            } else {
                gUnk_030000E8[0xB]--;
            }
        }
        if (gUnk_030000F4->x28 > 0x1D) {
            gUnk_030000F4->x17 = 0xD;
            gUnk_03000C10 = gUnk_080798E8[gUnk_030000F4->x17];
            gUnk_03000C08 = gUnk_08079938[gUnk_030000F4->x17];
            if (gUnk_030000F0->x2 == 0) {
                gUnk_030000F8[gUnk_030000E8[1]].x5 = 0;
                gUnk_030000E8[2] = gUnk_030000E8[3];
                gUnk_030000F8[gUnk_030000E8[2]].x5 = 1;
            } else if (gUnk_030000F0->x2 == 1) {
                gUnk_030000F8[gUnk_030000E8[3]].x5 = 0;
                gUnk_030000E8[2] = gUnk_030000E8[1];
                gUnk_030000F8[gUnk_030000E8[2]].x5 = 1;
            }
            gUnk_030000F4->x28 = 0;
        }
    }
}
