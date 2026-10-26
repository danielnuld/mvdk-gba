#include "player.h"

extern void (*gUnk_030009F4)(void);
extern void (*gUnk_030009F8)(void);
extern u32 gUnk_03001A1C;
extern u32 gUnk_03001938;

void sub_080572B4(void);
void sub_08057324(void);
void sub_08071E14(u32 a);

void sub_0806CF64(void)
{
    gUnk_030009F4 = sub_080572B4;
    gUnk_030009F8 = sub_08057324;
    gUnk_03001A1C |= 0x4300;
    sub_08071E14(0x12);
    gUnk_03001938 &= 0xFFFFFBFF;
}
