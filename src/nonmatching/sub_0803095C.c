/* NONMATCHING: spill slots in ROM order (w, h, w*h, sx, sy, pri, area<<16 at sp+8..0x20). Round 10: s32 oy and
 * u8 x03 (no extension), (e->x28 >> 8) first in the else arm, o->priority = pri->x1C (the bitfield masks: movs #3
 * before the load), *tile += / *vram += at the end, do-while(0) around the sv DMA (sv in r3, rows r6 as the ROM),
 * idx declared last: 238 -> 170. Left: register allocation - the ROM keeps e in r7, oi in sb, idx in sl, obj in r8,
 * row in ip (frame 0x24); ours puts e in r8, oi in sl, obj in sb and spills idx (frame 0x28). do-while on idx/e/obj
 * sets, a param copy of e or oi: no help.
 * Round 12: 170 -> 150 with the row offset as a variable (off = idx * sizeof(struct Row), used for row and the x02/x03
 * lookups): e now r7 and obj r8 as the ROM. greg dump: the ROM order is o r4 > off r5 > rows r6 > e r7 > row ip >
 * obj r8 > oi sb > idx sl (e cannot take r6). Nested asm uses of off/e/oi and do-while on rows/idx/obj reach that
 * order only partly and the diff count gets worse (178+); nesting the off set also boosts idx (it uses idx). */
#include "player.h"

struct Row {
    u8 x00;
    u8 pad_01;
    s8 x02;
    u8 x03;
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
        volatile u32 *dma = (volatile u32 *)0x040000D4;     \
        dma[0] = (u32)(src);                                \
        dma[1] = (u32)(dst);                                \
        dma[2] = (ctrl);                                    \
        dma[2];                                             \
    }

void sub_0803095C(struct Ent *e, u16 *oi, s16 *tile, u16 *vram)
{
    s32 w, h;
    s16 area;
    s32 sx;
    s32 sy;
    struct Pri *pri;
    struct Obj *obj;
    struct OamData *o;
    struct Row *row;
    s32 idx;

    sx = gUnk_03001724;
    sy = gUnk_030012F4;
    idx = e->x0A;
    pri = e->x14;
    obj = e->x00;
    if (obj->x0C->x08 < 0) {
        u32 packed;
        struct Row *rows;
        u16 sv;
        s32 oy;
        s32 off;

        o = &gUnk_03000EA0[*oi];
        rows = obj->x0C;
        packed = rows->x0C->x08;
        w = packed >> 24;
        h = (u8)(packed >> 16);
        area = w * h;
        if (packed & 0x40)
            sv = area >> 2;
        else
            sv = area >> 3;
        DMA3_SET(&e->oam, o, 0x84000002);
        off = idx * sizeof(struct Row);
        row = (struct Row *)((u8 *)rows->x0C + off);
        do { DMA3_SET(rows->x14 + row->x00 * (s16)sv * 4, 0x06010000 + *vram, (area / 4) | 0x84000000); } while (0);
        if (row->x08 & 0x80)
            sub_08041154(*oi);
        if (e->oam.hFlip) {
            s16 x = (e->x28 >> 8) - ((struct Row *)((u8 *)obj->x0C->x0C + off))->x02;
            o->x = x;
        } else {
            s16 x = (e->x28 >> 8) + ((struct Row *)((u8 *)obj->x0C->x0C + off))->x02;
            o->x = x;
        }
        oy = (e->x2C >> 8) + ((struct Row *)((u8 *)obj->x0C->x0C + off))->x03;
        o->y = oy;
        o->bpp = rows->x10->bpp;
        o->shape = rows->x10->shape;
        o->size = rows->x10->size;
        o->paletteNum = rows->x10->paletteNum;
        o->x = o->x - (sx - ((obj->x08 - w) >> 1));
        o->y = oy - (sy - ((obj->x09 - h) >> 1));
        o->tileNum = o->tileNum + *tile;
        o->priority = pri->x1C;
        *oi += 1;
        *tile = (area >> 5) + *tile;
        *vram += area;
    }
    DMA3_SET(&e->oam, &gUnk_03000EA0[*oi], 0x84000002);
    row = &obj->x0C[idx];
    DMA3_SET(obj->x14 + row->x00 * obj->x06 * 4, 0x06010000 + *vram, (obj->x02 >> 2) | 0x84000000);
    if (row->x08 & 0x80)
        sub_08041154(*oi);
    o = &gUnk_03000EA0[*oi];
    o->x = o->x - sx;
    o->y = o->y - sy;
    o->tileNum = o->tileNum + *tile;
    o->priority = pri->x1C;
    *oi += 1;
    *tile += obj->x04;
    *vram += obj->x02;
}
