#include "global.h"

struct Cfg {
    u8 pad[0x10];
    u32 x10, x14;
    u32 x18, x1C;
    u32 x20, x24;
};

extern struct Cfg *gUnk_030019AC;
extern void (*gUnk_030009F4)(void);
extern void (*gUnk_030009F8)(void);

void sub_08071C24(void);
void sub_080720AC(void);
void sub_08071990(u32, u32, u32, u32, u32, u32, u32);
void sub_08055AE4(void);
void sub_08053A70(void);
void sub_08053BB8(void);

void sub_08055A34(void)
{
    gUnk_030019AC->x20 = gUnk_030019AC->x10;
    gUnk_030019AC->x24 = gUnk_030019AC->x14;
    *(volatile u16 *)0x4000000 &= 0x7FFF;
    sub_08071C24();
    sub_080720AC();
    sub_08071990(0x16, 8, 0x10, 0x40, 0, 0x80, 0);
    sub_08055AE4();
    gUnk_030009F4 = sub_08053A70;
    gUnk_030009F8 = sub_08053BB8;
    gUnk_030009F4();
}
