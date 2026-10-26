#include "global.h"

struct St {
    u8 pad0[2];
    u8 x2;
};

struct Sel {
    u8 pad0[2];
    u16 x2;
    u8 pad4[9];
    u8 kind[3];
    u8 pad10[6];
    u8 x16;
    u8 x17;
    u8 pad18[0x10];
    u16 x28;
};

extern struct St *gUnk_030000F0;
extern struct Sel *gUnk_030000F4;
extern u32 gUnk_03000C10;
extern u32 gUnk_03000C08;
extern u32 gUnk_080798E8[];
extern u32 gUnk_08079938[];

void sub_08026568(void);
void sub_080262F0(void);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

void sub_08026640(void)
{
    sub_08026568();
    sub_080262F0();
    if (gUnk_030000F4->x28 >= gUnk_030000F4->x2) {
        u8 k = gUnk_030000F4->kind[gUnk_030000F4->x16];
        if (k == 0 || k == 3) {
            gUnk_030000F0->x2 = 0;
        } else if (k == 2 || k == 5) {
            gUnk_030000F0->x2 = 1;
        }
        gUnk_030000F4->x17 = 0xC;
        gUnk_03000C10 = gUnk_080798E8[gUnk_030000F4->x17];
        gUnk_03000C08 = gUnk_08079938[gUnk_030000F4->x17];
        gUnk_030000F4->x28 = 0;
        sub_08071990(0x6A, 8, 0x10, 0x40, 0, 0x80, 0);
    }
}
