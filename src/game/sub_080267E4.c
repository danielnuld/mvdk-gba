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
    u8 pad0;
    u8 x1;
    u8 x2;
    u8 x3;
    u8 pad4[4];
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

void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_0807204C(u32 a, u32 b, u32 c);

void sub_080267E4(void)
{
    if (gUnk_03000C0C <= 0x7F) {
        gUnk_03000C0C++;
        return;
    }
    if (gUnk_030000F0->x2 == 0) {
                if (gUnk_030000F8[gUnk_030000E8[2]].x3 != 0x58) {
            gUnk_030000F8[gUnk_030000E8[2]].x3--;
        }
    } else if (gUnk_030000F0->x2 == 1) {
                if (gUnk_030000F8[gUnk_030000E8[2]].x3 != 0x58) {
            gUnk_030000F8[gUnk_030000E8[2]].x3++;
        }
    }
    if (gUnk_030000F4->x28 > 0x63) {
        gUnk_030000F8[gUnk_030000E8[2]].x1 = 0x58;
        gUnk_030000F8[gUnk_030000E8[2]].x2 = 0x58;
        gUnk_030000F4->x17 = 0xE;
        gUnk_03000C10 = gUnk_080798E8[gUnk_030000F4->x17];
        gUnk_03000C08 = gUnk_08079938[gUnk_030000F4->x17];
        gUnk_030000F4->x28 = 0;
        sub_08071990(0xF7, 8, 0x10, 0x40, 0, 0x80, 0);
        sub_0807204C(0x45, 0x80, 0);
    }
}
