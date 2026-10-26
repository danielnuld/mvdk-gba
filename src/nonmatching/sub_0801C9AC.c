/* NONMATCHING: registers/order only: u16/u32 fill setup (r3=C4 reuse) and early address loads in the C3/C2 tail */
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

void sub_0801C9AC(void)
{
    u16 f16;
    u32 f32;

    if (gUnk_030000C4 != 0) {
        s16 i;
        struct Pic *pic;

        f16 = 0xA0;
        DMA3_SET(&f16, 0x07000000, 0x81000100);
        f32 = 0xA0;
        DMA3_SET(&f32, gUnk_03000EA0, 0x85000100);
        gUnk_030000BE = gUnk_0300192C = gUnk_03001930 = 0;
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
            gUnk_030000C3--;
            if ((s8)gUnk_030000C3 <= 0) {
                gUnk_030000C2++;
                if (*(s8 *)&gUnk_030000C2 >= 0x12)
                    gUnk_030000C2 = 0;
                gUnk_030000C3 = gUnk_085DED1C[*(s8 *)&gUnk_030000C2].b1;
            }
        }
    } else {
        u32 t;

        f16 = 0xA0;
        DMA3_SET(&f16, 0x07000000, 0x81000100);
        f32 = 0xA0;
        DMA3_SET(&f32, gUnk_03000EA0, 0x85000100);
        t = gUnk_030009D8;
        if (t > 0x77) {
            gUnk_03001930 = 0;
            gUnk_0300192C = 0;
            gUnk_030000BE = 0;
            if (t == 0x78)
                sub_08071990(0xF8, 8, 0x10, 0x40, 0, 0x80, 0);
            sub_0801C8B8();
        }
    }
    DMA3_SET(gUnk_03000EA0, 0x07000000, 0x84000100);
}
