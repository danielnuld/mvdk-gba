#include "player.h"

struct Pic {
    void *oam;
    u16 count;
    u16 pad6;
};

struct Row {
    u8 b0;
    u8 b1;
    u8 pad2[6];
    u32 x8;
    u8 pad_c[24];
};

extern u8 gUnk_030000C4;
extern u16 gUnk_030009D8;
extern u16 gUnk_03001930;
extern u16 gUnk_0300192C;
extern u16 gUnk_030000BE;
extern u8 gUnk_080797B0[];
extern u8 gUnk_030000C0;
extern struct Pic gUnk_08079868[];
extern u8 gUnk_030000C1;
extern struct Row gUnk_085DED1C[];
extern u8 gUnk_030000C2;
extern u8 gUnk_030000C3;
extern struct OamData gUnk_03000EA0[];

void sub_0801C758(u8, u8);
void sub_0801C42C(void);
void sub_0801B2CC(u32);
void sub_0801C51C(void *);
void sub_0801C8B8(void);
void sub_08071990(s32, s32, s32, s32, s32, s32, s32);

#define DMA3_SET(src, dst, ctrl) { volatile u32 *dma = (volatile u32 *)0x040000D4; dma[0] = (u32)(src); dma[1] = (u32)(dst); dma[2] = (ctrl); dma[2]; }

static inline s32 Ge(s32 a, s32 b) { return a >= b; }

void sub_0801C9AC(void)
{
    u16 f16;
    u32 f32;

    if (gUnk_030000C4 != 0) {
        s16 i;
        struct Pic *pic;

        { u16 *p = &f16; *p = 0xA0; }
        DMA3_SET(&f16, 0x07000000, 0x81000100);
        f32 = 0xA0;
        DMA3_SET(&f32, gUnk_03000EA0, 0x85000100);
        gUnk_03001930 = gUnk_0300192C = gUnk_030000BE = 0;
        if (gUnk_030009D8 > 0x3B) {
            for (i = 0; i < 8; i++)
                sub_0801C758(gUnk_080797B0[i], i);
            if (gUnk_030000C0 != 0)
                gUnk_030000C0 -= 5;
        }
        if (gUnk_030009D8 > 0x77) {
            pic = gUnk_08079868;
            {
                void *oam = pic[gUnk_030000C1].oam;

                sub_0801C42C();
                sub_0801B2CC(gUnk_085DED1C[gUnk_030000C2].x8);
                for (i = 0; i < pic[gUnk_030000C1].count; i++)
                    sub_0801C51C((u8 *)oam + i * 8);
            }
            {
                s8 *c2 = (s8 *)&gUnk_030000C2;
                s8 *c3 = (s8 *)&gUnk_030000C3;
                struct Row *tb = gUnk_085DED1C;
                s32 lim = 0x12;
                (*c3)--;
                if (*c3 <= 0) {
                    (*c2)++;
                    if (*c2 >= lim)
                        *c2 = 0;
                    *c3 = tb[*c2].b1;
                }
            }
        }
    } else {
        u32 t;

        { u16 *p = &f16; *p = 0xA0; }
        DMA3_SET(&f16, 0x07000000, 0x81000100);
        f32 = 0xA0;
        DMA3_SET(&f32, gUnk_03000EA0, 0x85000100);
        t = gUnk_030009D8;
        if (t > 0x77) {
            gUnk_03001930 = gUnk_0300192C = gUnk_030000BE = 0;
            if (t == 0x78)
                sub_08071990(0xF8, 8, 0x10, 0x40, 0, 0x80, 0);
            sub_0801C8B8();
        }
    }
    DMA3_SET(gUnk_03000EA0, 0x07000000, 0x84000100);
}
