#include "player.h"

extern u8 gUnk_03000A10[];
extern u8 gUnk_03001BD8[3];
extern u8 gUnk_030009D4;
extern void (*gUnk_030009F4)(void);
extern void (*gUnk_030009F8)(u32, u32, u32, u32);
extern void (*gUnk_03000A00)(void);

void sub_08029DB8(void);
void sub_08055AE4(void);
void sub_08053CD0(void);
void sub_08054C9C(u32, u32, u32, u32);
void sub_08055AA0(void);

void sub_080559D0(u8 a, u8 b, u8 c)
{
    gUnk_03000A10[0x30] = 0;
    gUnk_03001BD8[0] = a;
    gUnk_03001BD8[1] = b;
    gUnk_03001BD8[2] = c;
    if (gUnk_030009D4 == 0)
        sub_08029DB8();
    sub_08055AE4();
    gUnk_030009F4 = sub_08053CD0;
    gUnk_030009F8 = sub_08054C9C;
    gUnk_03000A00 = sub_08055AA0;
    gUnk_030009F4();
}
