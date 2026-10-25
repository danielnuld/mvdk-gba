#include "global.h"

extern u8 gUnk_03000A10[];
extern void (*gUnk_030009F4)(void);
extern void (*gUnk_030009F8)(void);
extern u32 gUnk_03001A1C;

void sub_080572B4(void);
void sub_08057324(void);
void sub_0804AB60(void);

void sub_08055AA0(void)
{
    gUnk_03000A10[0x30] = 1;
    gUnk_030009F4 = sub_080572B4;
    gUnk_030009F8 = sub_08057324;
    gUnk_03001A1C |= 0x2000;
    sub_0804AB60();
}
