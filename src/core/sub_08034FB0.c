#include "global.h"

struct OamData {
    u32 y:8;
    u32 affineMode:2;
    u32 objMode:2;
    u32 mosaic:1;
    u32 bpp:1;
    u32 shape:2;
    u32 x:9;
    u32 matrixNum:3;
    u32 hFlip:1;
    u32 vFlip:1;
    u32 size:2;
    u16 tileNum:10;
    u16 priority:2;
    u16 paletteNum:4;
    u16 affineParam;
};

struct Ent {
    u8 pad00[4];
    u8 x04;
    u8 x05;
    u8 pad06[2];
    u16 x08;
    u8 pad0A[2];
    u32 x0C;
    u8 pad10[0x10];
    s16 x20;
    s16 x22;
    u8 pad24[2];
    s16 x26;
};

struct Ctx {
    u8 pad[0x14];
    u8 x14;
};
extern struct Ctx gUnk_03001770;
extern struct OamData gUnk_03000EA0[];

void sub_08034FB0(struct Ent *e, s32 x, s32 y, u16 *p)
{
    s32 w = e->x20;
    s32 h = e->x22;
    s32 sh = gUnk_03001770.x14;
    u32 tile = e->x08;
    u32 pal;
    struct OamData *o;
    s32 row;
    s32 col;

    sh -= 2;
    pal = e->x04;
    if (e->x0C & 0x40)
        y -= e->x26;
    e->x05 = *p;
    o = &gUnk_03000EA0[*p];
    for (row = 0; row < h; row++, y += 8) {
        for (col = 0; col < w; ) {
            o->y = y;
            o->x = x + col * 8;
            o->tileNum = tile;
            o->paletteNum = pal;
            o->priority = 0;
            o->bpp = sh - 2;
            if (w - col > 3) {
                o->shape = 1;
                o->size = 1;
                col += 4;
                tile += 4 << sh;
            } else if (w - col > 1) {
                o->shape = 1;
                o->size = 0;
                col += 2;
                tile += 2 << sh;
            } else {
                col += 1;
                tile += 1 << sh;
            }
            o++;
        }
    }
    *p = o - gUnk_03000EA0;
}
