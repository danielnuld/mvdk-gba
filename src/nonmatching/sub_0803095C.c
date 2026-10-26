/* NONMATCHING: first draft only (logic read from the ROM, large register and evaluation-order differences remain) */
#include "player.h"

struct Row {
    u8 x00;
    u8 pad_01;
    s8 x02;
    s8 x03;
    u8 pad_04[4];
    s32 x08;
    struct Row *x0C;
    struct OamData *x10;
    u32 x14;
    u8 pad_18[0xC];
};

struct Obj {
    u8 pad_00[2];
    u16 x02;
    s16 x04;
    u16 x06;
    u8 x08;
    u8 x09;
    u8 pad_0A[2];
    struct Row *x0C;
    u8 pad_10[4];
    u32 x14;
};

struct Pri {
    u8 pad_00[0x1C];
    u8 x1C;
};

struct Ent {
    struct Obj *x00;
    u8 pad_04[6];
    s16 x0A;
    u8 pad_0C[8];
    struct Pri *x14;
    struct OamData oam;
    u8 pad_20[8];
    s32 x28;
    s32 x2C;
};

extern s16 gUnk_03001724;
extern s16 gUnk_030012F4;
extern struct OamData gUnk_03000EA0[];

void sub_08041154(u32 a);

#define DMA3_SET(src, dst, ctrl)                            \
    {                                                       \
        dma[0] = (u32)(src);                                \
        dma[1] = (u32)(dst);                                \
        dma[2] = (ctrl);                                    \
        dma[2];                                             \
    }

void sub_0803095C(struct Ent *e, u16 *oi, s16 *tile, u16 *vram)
{
    s32 sx = gUnk_03001724;
    s32 sy = gUnk_030012F4;
    s32 idx = e->x0A;
    struct Pri *pri = e->x14;
    struct Obj *obj = e->x00;
    struct Row *rows = obj->x0C;
    struct OamData *o;
    struct Row *row;
    u32 packed;
    u32 w;
    u32 h;
    s32 area;
    u16 sv;
    s32 ctrl;
    s16 ox;
    u8 oy;

    if (rows->x08 < 0) {
        volatile u32 *dma = (volatile u32 *)0x040000D4;
        o = &gUnk_03000EA0[*oi];
        packed = rows->x0C->x08;
        w = packed >> 24;
        h = (packed >> 16) & 0xFF;
        area = w * h;
        if ((packed & 0x40) == 0) {
            sv = (s16)area >> 3;
        } else {
            sv = (s16)area >> 2;
        }
        DMA3_SET(&e->oam, o, 0x84000002);
        row = &rows->x0C[idx];
        ctrl = (s16)area;
        if (ctrl < 0) {
            ctrl += 3;
        }
        DMA3_SET(rows->x14 + (s16)sv * row->x00 * 4, 0x06010000 + *vram, (ctrl >> 2) | 0x84000000);
        if (row->x08 & 0x80) {
            sub_08041154(*oi);
        }
        if (e->oam.hFlip) {
            ox = (e->x28 >> 8) - obj->x0C->x0C[idx].x02;
        } else {
            ox = obj->x0C->x0C[idx].x02 + (e->x28 >> 8);
        }
        o->x = ox;
        oy = (e->x2C >> 8) + obj->x0C->x0C[idx].x03;
        o->y = oy;
        o->bpp = rows->x10->bpp;
        o->shape = rows->x10->shape;
        o->size = rows->x10->size;
        o->paletteNum = rows->x10->paletteNum;
        o->x = o->x - (sx - ((obj->x08 - w) >> 1));
        o->y = oy - (sy - ((obj->x09 - h) >> 1));
        o->tileNum = o->tileNum + *tile;
        o->priority = pri->x1C & 3;
        *oi += 1;
        *tile += area >> 5;
        *vram += area;
    }
    {
        volatile u32 *dma = (volatile u32 *)0x040000D4;
        o = &gUnk_03000EA0[*oi];
        DMA3_SET(&e->oam, o, 0x84000002);
        row = &obj->x0C[idx];
        DMA3_SET(obj->x14 + obj->x06 * row->x00 * 4, 0x06010000 + *vram, (obj->x02 >> 2) | 0x84000000);
    }
    if (row->x08 & 0x80) {
        sub_08041154(*oi);
    }
    o = &gUnk_03000EA0[*oi];
    o->x = o->x - sx;
    o->y = o->y - sy;
    o->tileNum = o->tileNum + *tile;
    o->priority = pri->x1C & 3;
    *oi += 1;
    *tile += obj->x04;
    *vram += obj->x02;
}
