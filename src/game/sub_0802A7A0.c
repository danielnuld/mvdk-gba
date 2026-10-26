#include "player.h"

struct Rec {
    u8 pad0[6];
    u16 x6;
    u16 x8;
    u16 xA;
    u8 padC[4];
    u32 x10;
    u32 x14;
};

struct Ent {
    struct Rec *rec;
    u32 idx;
    s16 x8;
    u16 xA;
};

extern struct Rec *gUnk_08079ED0;
extern struct Ent gUnk_08079F00[];
extern u16 gUnk_03000138[];
extern u8 gUnk_06010000[];
extern struct OamData gUnk_03000EA0[];

void sub_0802A7A0(u16 *idx, u16 *p1, u16 *p2)
{
    struct Rec *r;
    struct Ent *e;
    volatile u32 *dma;
    s16 i;
    s16 k;

    e = gUnk_08079F00;
    r = gUnk_08079ED0;
    i = 0;
    dma = (volatile u32 *)0x040000D4;
    do {
        dma[0] = r->x14;
        dma[1] = 0x06010000 + *p2;
        dma[2] = (u16)(r->x8 >> 2) | 0x84000000;
        dma[2];
        gUnk_03000138[i] = *p1;
        *p1 += r->x6;
        *p2 += r->x8;
        i++;
        r++;
    } while (i <= 11);
    k = 0;
    do {
        volatile u32 *d2 = (volatile u32 *)0x040000D4;
        d2[0] = e->rec->x10;
        d2[1] = (u32)&gUnk_03000EA0[*idx];
        d2[2] = 0x84000002;
        d2[2];
        gUnk_03000EA0[*idx].tileNum = gUnk_03000EA0[*idx].tileNum + gUnk_03000138[e->idx];
        gUnk_03000EA0[*idx].x = e->x8;
        gUnk_03000EA0[*idx].y = e->xA;
        gUnk_03000EA0[*idx].priority = 0;
        (*idx)++;
        k++;
        e++;
    } while ((u16)k <= 0x2A);
}
