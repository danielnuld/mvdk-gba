#include "global.h"

extern s32 gUnk_030009C0;
extern u8 gUnk_03000028;
extern u8 gUnk_030009E8;
extern s32 gUnk_03000034;
extern u8 gUnk_03000029;
extern u8 gUnk_03000032;
extern u8 gUnk_03000030;
extern u8 gUnk_03000031;

void sub_08007170(void);
void sub_08004634();
s8 sub_08040EE8();
u8 *sub_08040F30();
void sub_08033FAC();
void sub_08033FC8();
s32 sub_08071FE4();
void sub_0807204C();

void sub_0800748C(void)
{
    s32 st;
    u8 *o;

    sub_08007170();
    st = gUnk_030009C0;
    if (st != 2)
        gUnk_030009C0 = 5;
    sub_08004634(1);
    gUnk_030009C0 = st;
    o = sub_08040F30(sub_08040EE8(2));
    if (o == 0)
        o = sub_08040F30(sub_08040EE8(0));
    if (o != 0)
        sub_08033FAC((s16)((*(s32 *)(o + 0x20) >> 7) - 0xf0), (s16)((*(s32 *)(o + 0x24) >> 7) - 0xa0));
    gUnk_03000028 = 0;
    gUnk_030009E8 = 0;
    sub_08033FC8();
    gUnk_03000034 = 0;
    gUnk_03000029 = 0;
    gUnk_03000032 = 0;
    gUnk_03000030 = 0;
    gUnk_03000031 = 0;
    if (sub_08071FE4() != 0xb)
        sub_0807204C(0xb, 0x80, 1);
}
