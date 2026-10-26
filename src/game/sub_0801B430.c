#include "global.h"

struct Rec {
    u16 n;
    u8 pad[2];
    u32 x4;
    u8 x8[4];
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

struct Item *sub_08034854(u32);

void sub_0801B430(u32 *tbl, u32 a, s32 off, u32 c)
{
    struct Rec *r;
    u32 i;
    struct Item *it;

    if (*tbl != 0) {
        if (gUnk_03000098 == 0)
            gUnk_03000098 = sub_08034854(0x640);
        r = (struct Rec *)(tbl + 1);
        for (i = 0; i < *tbl; i++) {
            if (gUnk_0300009C < 100) {
                it = &gUnk_03000098[gUnk_0300009C];
                it->xC = r;
                it->x0 = a;
                it->x9 = c;
                it->xA = r->x8[3];
                it->x8 = 0;
                it->x4 = r->x4 + off;
                gUnk_0300009C++;
            }
            r = (struct Rec *)((u8 *)r + (r->n * 4 + 8));
        }
    }
}
