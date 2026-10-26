/* NONMATCHING: registers only (b/hi/lo pseudos land in other regs; logic and pools match) */
#include "player.h"

struct OamCtx {
    u8 pad0[2];
    u16 index;
    u8 pad4[4];
    u16 w8;
    u16 wA;
    u16 wC;
    u8 padE[6];
    u16 w14;
};


struct Ent36 {
    u8 pad0[8];
    u32 flags;
    u8 pad0C[0x18];
};

struct XY {
    u32 x;
    u32 y;
};

struct Spr {
    s16 x;
    u16 y;
    u8 pad4[8];
    struct Ent36 *ents;
    u32 src;
    u8 pad14[4];
};

extern s8 gUnk_03000083;
extern u8 gUnk_03000C28;
extern s8 gUnk_03000082;
extern s8 gUnk_0300008A;
extern s8 gUnk_03000088;
extern struct Ent36 gUnk_085C7A78[];
extern struct XY gUnk_08078944[];
extern struct Spr gUnk_08078AB4[];
extern u8 gUnk_080763F4[];
void *memcpy(void *, const void *, u32);
extern struct OamCtx *gUnk_03000094;
extern struct OamData gUnk_03000EA0[];

#define DMA3_SET(src, dst, ctrl)                         {                                                        volatile u32 *dma = (volatile u32 *)0x040000D4;         dma[0] = (u32)(src);                                 dma[1] = (u32)(dst);                                 dma[2] = (ctrl);                                     dma[2];                                          }

void sub_08017600(u8 a, u8 b)
{
    u8 pal[8];
    u32 hi;
    u32 lo;
    u32 f;

    memcpy(pal, gUnk_080763F4, 8);
    if (gUnk_03000083 != 0)
        return;
    if (gUnk_03000C28 != 0)
        return;
    if (gUnk_03000082 == 2) {
        if ((s8)b < 0)
            return;
        f = gUnk_085C7A78[gUnk_0300008A].flags;
        hi = (f & 0xF00) >> 8;
        lo = (f & 0xF000) >> 12;
        if (hi == 0xF && lo == 0)
            hi = 0x10;
        else if (hi == 0 && lo == 0xF)
            lo = 0x10;
        *(u16 *)0x04000050 = 0x3F40;
        *(u16 *)0x04000052 = lo | (hi << 8);
        DMA3_SET(0x085C7D00, &gUnk_03000EA0[gUnk_03000094->index], 0x84000002);
        gUnk_03000EA0[gUnk_03000094->index].tileNum += gUnk_03000094->w14;
        gUnk_03000EA0[gUnk_03000094->index].objMode = 1;
        gUnk_03000EA0[gUnk_03000094->index].paletteNum = pal[(s8)b];
        gUnk_03000EA0[gUnk_03000094->index].x = gUnk_08078944[(s8)a].x - 8;
        *(u8 *)&gUnk_03000EA0[gUnk_03000094->index] = gUnk_08078944[(s8)a].y - 8;
        gUnk_03000EA0[gUnk_03000094->index].priority = 2;
        gUnk_03000094->index++;
    } else if (gUnk_03000082 == 3) {
        struct Spr *s;

        if ((s8)b < 0)
            b = 7;
        s = &gUnk_08078AB4[(s8)b];
        f = s->ents[gUnk_03000088].flags;
        hi = (f & 0xF00) >> 8;
        lo = (f & 0xF000) >> 12;
        if (hi == 0xF && lo == 0)
            hi = 0x10;
        else if (hi == 0 && lo == 0xF)
            lo = 0x10;
        *(u16 *)0x04000050 = 0x3F40;
        *(u16 *)0x04000052 = lo | (hi << 8);
        DMA3_SET(s->src, &gUnk_03000EA0[gUnk_03000094->index], 0x84000002);
        gUnk_03000EA0[gUnk_03000094->index].objMode = 1;
        if ((s8)b <= 5)
            gUnk_03000EA0[gUnk_03000094->index].tileNum += gUnk_03000094->w8;
        else if ((s8)b == 7)
            gUnk_03000EA0[gUnk_03000094->index].tileNum += gUnk_03000094->wC;
        else
            gUnk_03000EA0[gUnk_03000094->index].tileNum += gUnk_03000094->wA;
        gUnk_03000EA0[gUnk_03000094->index].paletteNum = pal[(s8)b];
        gUnk_03000EA0[gUnk_03000094->index].x = s->x;
        *(u8 *)&gUnk_03000EA0[gUnk_03000094->index] = s->y;
        gUnk_03000EA0[gUnk_03000094->index].priority = 0;
        gUnk_03000094->index++;
    }
}
