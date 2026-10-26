#include "global.h"

struct A {
    u8 x00, x01, x02;
};

struct B {
    u16 x00;
    u8 x02, x03;
    u8 x04[0x12];
    u8 x16, x17;
    u8 pad[0x10];
    u16 x28;
};

extern struct A *gUnk_030000F0;
extern struct B *gUnk_030000F4;
extern u32 gUnk_03000C10, gUnk_03000C08;
extern u32 gUnk_080798E8[], gUnk_08079938[];

void sub_08025EC0(void);
void sub_08025AF4(void);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

void sub_08025FA8(void)
{
    sub_08025EC0();
    sub_08025AF4();
    if (gUnk_030000F4->x28 >= gUnk_030000F4->x00) {
        u8 t = gUnk_030000F4->x04[gUnk_030000F4->x16];
        if (t == 0 || t == 3)
            gUnk_030000F0->x02 = 0;
        else if (t == 1 || t == 4)
            gUnk_030000F0->x02 = 1;
        else if (t == 2 || t == 5)
            gUnk_030000F0->x02 = 2;
        gUnk_030000F0->x01 = 0;
        gUnk_030000F4->x16 = 0;
        gUnk_030000F4->x17 = 9;
        gUnk_03000C10 = gUnk_080798E8[gUnk_030000F4->x17];
        gUnk_03000C08 = gUnk_08079938[gUnk_030000F4->x17];
        gUnk_030000F4->x28 = 0;
        sub_08071990(0x6A, 8, 0x10, 0x40, 0, 0x80, 0);
    }
}
