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

#define SETPAL(bit)                                     if (gUnk_03000A10.x37 & (bit))                          gUnk_03000EA0[*p].paletteNum = 8;               else                                                    gUnk_03000EA0[*p].paletteNum = 10

void sub_08008EBC(u16 *p)
{
    u8 tbl[0x20];
    volatile u32 *DMA;

    memcpy(tbl, gUnk_08076368, 0x1F);
    if (gUnk_03000A10.x39 == 1 && tbl[gUnk_03000A10.x31] != 0) {
        if (gUnk_0300170C > 0xA0 && gUnk_03000B80 != 5) {
            DMA = (volatile u32 *)0x040000D4;
            DMA[0] = (u32)gUnk_082E84D4;
            DMA[1] = (u32)&gUnk_03000EA0[*p];
            DMA[2] = 0x84000002;
            DMA[2];
            gUnk_03000EA0[*p].x = 0x68;
            gUnk_03000EA0[*p].y = 8;
            gUnk_03000EA0[*p].tileNum = gUnk_03000A10.x28;
            SETPAL(1);
            *p = *p + 1;
            DMA = (volatile u32 *)0x040000D4;
            DMA[0] = (u32)gUnk_082E84D4;
            DMA[1] = (u32)&gUnk_03000EA0[*p];
            DMA[2] = 0x84000002;
            DMA[2];
            gUnk_03000EA0[*p].x = 0x68;
            gUnk_03000EA0[*p].y = 0x78;
            gUnk_03000EA0[*p].vFlip = 1;
            gUnk_03000EA0[*p].tileNum = gUnk_03000A10.x28;
            SETPAL(2);
            *p = *p + 1;
        }
        if (gUnk_03001720 > 0xF0) {
            DMA = (volatile u32 *)0x040000D4;
            DMA[0] = (u32)gUnk_082E8A50;
            DMA[1] = (u32)&gUnk_03000EA0[*p];
            DMA[2] = 0x84000002;
            DMA[2];
            gUnk_03000EA0[*p].x = 8;
            gUnk_03000EA0[*p].y = 0x40;
            gUnk_03000EA0[*p].tileNum = gUnk_03000A10.x2C;
            SETPAL(4);
            *p = *p + 1;
            DMA = (volatile u32 *)0x040000D4;
            DMA[0] = (u32)gUnk_082E8A50;
            DMA[1] = (u32)&gUnk_03000EA0[*p];
            DMA[2] = 0x84000002;
            DMA[2];
            gUnk_03000EA0[*p].x = 200;
            gUnk_03000EA0[*p].y = 0x40;
            gUnk_03000EA0[*p].hFlip = 1;
            gUnk_03000EA0[*p].tileNum = gUnk_03000A10.x2C;
            SETPAL(8);
            *p = *p + 1;
        }
    }
}
