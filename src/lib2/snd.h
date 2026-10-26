#ifndef SNDHW_H
#define SNDHW_H

#include "global.h"

typedef volatile u8 vu8;
typedef volatile u16 vu16;

#define REG_SOUNDCNT_L (*(vu16 *)0x04000080)
#define REG_SOUNDCNT_H (*(vu16 *)0x04000082)
#define REG_IE (*(vu16 *)0x04000200)

struct SEnt {
    u16 delay;
    u8 chan;
    u8 type;
    union {
        struct {
            u16 a;
            u16 b;
        } h;
        s32 w;
    } u;
};

struct SSong {
    u8 pad_00[0x26];
    u16 count;
    struct SEnt e[1];
};

struct SCh {
    s32 cur;
    s32 step;
    s32 tgt;
};

struct S {
    vu8 state;
    vu8 busy;
    u16 x02;
    struct SCh ch[3];
    u8 pad_28[0xC];
    u32 idx;
    u32 delay;
    struct SSong *song;
};

struct HwEnt {
    vu16 *p0;
    vu16 *p1;
    u16 mask;
    u16 pad;
};

extern struct S gUnk_03000840;
extern struct HwEnt gUnk_08B3A4AC[];

#endif
