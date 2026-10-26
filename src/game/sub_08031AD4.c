#include "player.h"

struct Unk08031AD4 {
    u8 x00;
    u8 x01;
    u8 pad_02[6];
    s16 x08;
    s16 x0A;
};

extern struct Unk08031AD4 *gUnk_03000284;
extern s16 gUnk_03001724;
extern s16 gUnk_030012F4;
extern struct OamData gUnk_03000EA0[];
extern const u8 gUnk_082EC748[];
extern const u8 gUnk_0807DC90[];
extern u32 gUnk_03001B30[];

#define DMA3_SET(src, dst, ctrl)                    \
    {                                               \
        volatile u32 *dma = (volatile u32 *)0x040000D4;  \
        dma[0] = (u32)(src);                        \
        dma[1] = (u32)(dst);                        \
        dma[2] = (ctrl);                            \
        dma[2];                                     \
    }

void sub_08031AD4(u16 *a)
{
    s32 i;
    s32 j;
    u8 *p;
    u32 c;
    s32 sx;
    s32 sy;
    struct Unk08031AD4 *e;
    struct OamData *o;

    for (i = 0; i < 6; i++) {
        e = &gUnk_03000284[i];
        if (e->x00 != 0) {
            sx = e->x08 - gUnk_03001724;
            sy = e->x0A - gUnk_030012F4;
            p = (u8 *)e + (e->x01 + 2);
            if (sy >= -0x40) {
            if (sy <= 0xA0) {
                for (j = 0; j <= e->x01; j++, p--) {
                    c = *p;
                    o = &gUnk_03000EA0[*a];
                    DMA3_SET(gUnk_082EC748, o, 0x84000002);
                    o->x = sx + j * gUnk_0807DC90[c];
                    o->y = sy;
                    o->tileNum = c * 2 + gUnk_03001B30[1];
                    o->paletteNum = 6;
                    *a += 1;
                }
            }
            }
        }
    }
}
