#include "global.h"

extern u8 gUnk_030001A0[];
extern u8 gUnk_030009EC;
extern u16 gUnk_0300192C;
extern u16 gUnk_03001930;
extern u32 gUnk_03000B54;
extern u8 gUnk_03000DCC;
extern void (*gUnk_03000A00)(void);

void sub_08034898(u32);
void sub_0807204C(u32, u32, u32);
void sub_0805727C(void);
void sub_08057420(u32);
void sub_08038B18(void);
void sub_0802D608(void);

void sub_0802D510(void)
{
    sub_08034898(0);
    sub_0807204C(gUnk_030001A0[5], 0x80, 1);
    sub_0805727C();
    sub_08057420(*(u32 *)gUnk_030001A0);
    gUnk_030009EC = 0;
    gUnk_0300192C = 0;
    gUnk_03001930 = 0;
    gUnk_03000B54 = 0;
    gUnk_03000DCC = 0;
    gUnk_03000A00 = sub_0802D608;
    sub_08038B18();
    *(u16 *)0x04000000 &= 0xFF7F;
}
