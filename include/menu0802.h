#ifndef MENU0802_H
#define MENU0802_H

#include "global.h"

struct MenuA {
    u8 x0;
    u8 state;
    u8 timer;
    u8 x3;
    u8 x4;
    u8 pad5[3];
    u32 x8;
    u32 xC;
    u16 x10;
    u16 x12;
    u16 x14;
};

struct MenuB {
    u8 x0;
    u8 x1;
    u8 x2;
    u8 x3;
    u8 x4;
    u8 x5;
    u8 x6;
    u8 x7;
    u8 x8;
    u8 x9;
    u8 xA;
    u8 xB;
};

struct MenuC {
    u8 pad[0x124];
    u16 *hdr;
    u16 *h128;
    u16 *h12C;
    u16 *h130;
    u16 *h134;
    u16 *h138;
    u16 *h13C;
    u16 *hdr2;
};

struct MenuEnt {
    u8 kind;
    u8 x1;
    u8 x2;
    u8 x3;
    u8 x4;
    u8 x5;
    u8 x6;
    u8 pad7;
};

extern struct MenuC *gUnk_030000CC;
extern struct MenuB *gUnk_030000D0;
extern struct MenuA *gUnk_030000D4;
extern struct MenuEnt *gUnk_030000D8;
extern u32 gUnk_030000DC;
extern u32 gUnk_030000E0;
extern u32 gUnk_08079878[];
extern u32 gUnk_080798B0[];

#define MENU_SETSTATE(n)                                      \
    gUnk_030000D4->state = (n);                               \
    gUnk_030000DC = gUnk_08079878[gUnk_030000D4->state];      \
    gUnk_030000E0 = gUnk_080798B0[gUnk_030000D4->state];      \
    gUnk_030000D4->x14 = 0

void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

#endif
