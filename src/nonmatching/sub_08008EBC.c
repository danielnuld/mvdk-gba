/* NONMATCHING: registers only (ROM: p r7, &A10 r6, x39 r5, oam r4, DMA source in ip; ours: p r6, A10 r5, x39 r7, source r4, oam ip) */
#include "player.h"

struct Unk03000A10 {
    u8 pad00[0x28];
    u32 x28;
    u32 x2C;
    u8 pad30[1];
    u8 x31;
    u8 pad32[5];
    u8 x37;
    u8 pad38[1];
    u8 x39;
};

extern struct Unk03000A10 gUnk_03000A10;
extern s16 gUnk_0300170C;
extern s16 gUnk_03001720;
extern s8 gUnk_03000B80;
extern struct OamData gUnk_03000EA0[];
extern u8 gUnk_08076368[];
extern u8 gUnk_082E84D4[];
extern u8 gUnk_082E8A50[];

void *memcpy(void *, const void *, u32);

#define B(n) (((u8 *)&oam[*p])[n])
#define SETPAL(bit)     if (gUnk_03000A10.x37 & (bit)) {         q = (u8 *)&oam[*p];         b = q[5];         f = 0x80;     } else {         q = (u8 *)&oam[*p];         b = q[5];         f = 0xA0;     }     q[5] = (b & 0xF) | f

void sub_08008EBC(u16 *p)
{
    u8 tbl[0x20];
    struct OamData *oam;
    volatile u32 *DMA;
    u8 *q;
    u8 b, f;

    memcpy(tbl, gUnk_08076368, 0x1F);
    if (gUnk_03000A10.x39 == 1 && tbl[gUnk_03000A10.x31] != 0) {
        if (gUnk_0300170C > 0xA0 && gUnk_03000B80 != 5) {
            DMA = (volatile u32 *)0x040000D4;
            DMA[0] = (u32)gUnk_082E84D4;
            oam = gUnk_03000EA0;
            DMA[1] = (u32)&oam[*p];
            DMA[2] = 0x84000002;
            DMA[2];
            oam[*p].x = 0x68;
            oam[*p].y = 8;
            oam[*p].tileNum = gUnk_03000A10.x28;
            SETPAL(1);
            *p = *p + 1;
            DMA = (volatile u32 *)0x040000D4;
            DMA[0] = (u32)gUnk_082E84D4;
            DMA[1] = (u32)&oam[*p];
            DMA[2] = 0x84000002;
            DMA[2];
            oam[*p].x = 0x68;
            oam[*p].y = 0x78;
            B(3) = B(3) | 0x20;
            oam[*p].tileNum = gUnk_03000A10.x28;
            SETPAL(2);
            *p = *p + 1;
        }
        if (gUnk_03001720 > 0xF0) {
            DMA = (volatile u32 *)0x040000D4;
            DMA[0] = (u32)gUnk_082E8A50;
            oam = gUnk_03000EA0;
            DMA[1] = (u32)&oam[*p];
            DMA[2] = 0x84000002;
            DMA[2];
            oam[*p].x = 8;
            oam[*p].y = 0x40;
            oam[*p].tileNum = gUnk_03000A10.x2C;
            SETPAL(4);
            *p = *p + 1;
            DMA = (volatile u32 *)0x040000D4;
            DMA[0] = (u32)gUnk_082E8A50;
            DMA[1] = (u32)&oam[*p];
            DMA[2] = 0x84000002;
            DMA[2];
            oam[*p].x = 200;
            oam[*p].y = 0x40;
            B(3) = B(3) | 0x10;
            oam[*p].tileNum = gUnk_03000A10.x2C;
            SETPAL(8);
            *p = *p + 1;
        }
    }
}
