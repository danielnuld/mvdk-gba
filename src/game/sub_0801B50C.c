#include "global.h"

struct Rec {
    u8 pad[2];
    u8 x2;
    u8 x3;
};

struct Item {
    u32 x0;
    u32 x4;
    u8 x8;
    u8 x9;
    u16 xA;
    struct Rec *xC;
};

extern struct Item *gUnk_03000098;
extern s32 gUnk_0300009C;

void sub_0801B50C(u16 id)
{
    s32 i;
    struct Item *it;

    for (i = 0; i < gUnk_0300009C; i++) {
        struct Item *b = gUnk_03000098;
        it = (struct Item *)(i * 16 + (u32)b);
        if (it->xC->x2 == (s16)id) {
            it->x8 = 0;
            it->xA = 2;
            it->xC->x3 = 0;
            return;
        }
    }
}
