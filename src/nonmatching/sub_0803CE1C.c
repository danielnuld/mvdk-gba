/* NONMATCHING: the hFlip if/else that sets oam->x in the sub-sprite block: ROM computes x in both branches and shares the 9-bit store (lsls/lsrs #0x17) after the join and its else branch loads obj->x before the offset; a shared temp (or ?:) gets that tail but throws the whole register allocation off (obj r8 instead of r6). Everything else matches. */
#include "player.h"

/* the 0x24-byte animation cell obj->x88 points at */
struct AnimCell {
    u8 tile;
    u8 x01;
    s8 xOffset;
    s8 yOffset;
    u32 x04;
    s32 flags;  /* < 0: has a sub-sprite (x0C..x14); 0x80: semi-transparent */
    struct AnimCell *sub;
    struct OamData *oam;
    u32 tiles;
    u8 pad18[0xC];
};

struct CE1CSize {
    u8 x00;
    u8 width;
    u8 height;
};

struct CE1CArg {
    u8 pad[6];
    u16 oamIndex;
};

extern s16 gUnk_03001724;
extern s16 gUnk_030012F4;
extern u32 gUnk_03001A1C;
extern u32 gUnk_030019A0;
extern struct OamData gUnk_03000EA0[];

void sub_0803CD7C(struct Player *obj, u16 *oamIndex, u16 *tileNum, u16 *vramOffset, u32 arg);

#define DMA3_SET(src, dst, ctrl)                            \
    {                                                       \
        volatile u32 *dma = (volatile u32 *)0x040000D4;     \
        dma[0] = (u32)(src);                                \
        dma[1] = (u32)(dst);                                \
        dma[2] = (ctrl);                                    \
        dma[2];                                             \
    }

void sub_0803CE1C(struct Player *obj, u16 *oamIndex, u16 *tileNum, u16 *vramOffset, u32 arg, struct CE1CArg *out)
{
    s32 w, h, size;
    s32 camX = gUnk_03001724;
    s32 camY = gUnk_030012F4;
    struct AnimCell *cell, *cell2;
    struct OamData *oam;
    u32 f;
    s16 s;
    u8 y;

    if (gUnk_03001A1C & 0x200)
        sub_0803CD7C(obj, oamIndex, tileNum, vramOffset, arg);
    cell2 = (struct AnimCell *)obj->x88;
    if (cell2->flags < 0) {
        cell = (struct AnimCell *)obj->x88;
        oam = &gUnk_03000EA0[*oamIndex];
        w = (u32)cell->sub->flags >> 24;
        h = (u8)((u32)cell->sub->flags >> 16);
        size = w * h;
        if (cell->sub->flags & 0x40)
            s = (s16)size >> 2;
        else
            s = (s16)size >> 3;
        DMA3_SET(&obj->oam, oam, 0x84000002);
        DMA3_SET(cell->tiles + cell->sub[obj->x02].tile * s * 4, 0x06010000 + *vramOffset, ((s16)size / 4) | 0x84000000);
        if (cell->sub[obj->x02].flags & 0x80)
            gUnk_03000EA0[*oamIndex].objMode = 1;
        if (obj->oam.hFlip)
                oam->x = (obj->x >> 8) - ((struct AnimCell *)obj->x88)->sub[obj->x02].xOffset;
        else
                oam->x = (obj->x >> 8) + ((struct AnimCell *)obj->x88)->sub[obj->x02].xOffset;
        oam->y = (obj->y >> 8) + ((struct AnimCell *)obj->x88)->sub[obj->x02].yOffset;
        oam->bpp = cell->oam->bpp;
        oam->shape = cell->oam->shape;
        oam->size = cell->oam->size;
        oam->paletteNum = cell->oam->paletteNum;
        oam->x -= camX - ((((struct CE1CSize *)obj->x84)->width - w) >> 1);
        oam->y -= camY - ((((struct CE1CSize *)obj->x84)->height - h) >> 1);
        oam->tileNum += *tileNum;
        oam->priority = 1;
        (*oamIndex)++;
        *tileNum += (s16)size >> 5;
        *vramOffset += size;
    }
    DMA3_SET(&obj->oam, &gUnk_03000EA0[*oamIndex], 0x84000002);
    DMA3_SET(obj->x94 + ((struct AnimCell *)obj->x88)[obj->x02].tile * obj->x5A * 4, 0x06010000 + *vramOffset,
             (obj->x56 >> 2) | 0x84000000);
    if (((struct AnimCell *)obj->x88)[obj->x02].flags & 0x80)
        gUnk_03000EA0[*oamIndex].objMode = 1;
    out->oamIndex = *oamIndex;
    oam = &gUnk_03000EA0[*oamIndex];
    oam->x -= camX;
    oam->y -= camY;
    oam->tileNum += *tileNum;
    if (obj->x00 == 0xB || obj->x00 == 0x14 || obj->x00 == 0x15 || obj->x00 == 0x16 || obj->x00 == 0x73
        || (obj->x00 == 0x18 && obj->x04 <= 12)
        || (obj->x00 == 0x87 && (u16)(obj->x04 - 3) > 0x2C)
        || (obj->x00 == 0x88 && (u16)(obj->x04 - 3) > 0x2C))
        oam->priority = 2;
    else if ((obj->x00 == 0x19 && !(gUnk_030019A0 & 0x40000)) || obj->x00 == 0x26)
        oam->priority = 3;
    else if ((u16)(obj->x00 - 0x87) <= 1 && obj->x04 <= 6)
        oam->priority = 0;
    else
        oam->priority = 1;
    (*oamIndex)++;
    *tileNum += obj->x58;
    *vramOffset += obj->x56;
}
