#include "global.h"

struct Row {
    u8 x0;
    u8 pad[0x23];
};

struct Slot {
    u8 pad[0x13];
    u8 x13;
    u8 pad_14[0x37C - 0x14];
};

extern u16 gUnk_0300192C;
extern u16 gUnk_03001930;
extern u16 gUnk_03000042;
extern u16 gUnk_03000044;
extern u16 gUnk_03000046;
extern u16 gUnk_03000048;
extern u16 gUnk_0300004A;
extern u16 gUnk_0300004C;
extern u16 gUnk_0300004E;
extern u16 gUnk_03000050;
extern u16 gUnk_03000052;
extern u16 gUnk_03000054[2];
extern u8 gUnk_03000058;
extern u8 gUnk_0300005E;
extern u8 gUnk_03000060;
extern struct Slot *gUnk_08078900;
extern struct Row gUnk_085FEFE4[];
extern struct Row gUnk_08615BB4[];
extern struct Row gUnk_0860C0B4[];
extern struct Row gUnk_0860A224[];
extern struct Row gUnk_08602D04[];
extern struct Row gUnk_08600E74[];
extern struct Row gUnk_08606794[];
extern struct Row gUnk_085FB554[];
extern struct Row gUnk_0860FB44[];
extern struct Row gUnk_08618064[];
extern u8 gUnk_0860C344[];
extern u8 gUnk_0860A4B4[];
extern u8 gUnk_08602F94[];
extern u8 gUnk_08601104[];
extern u8 gUnk_08606A24[];
extern u8 gUnk_085FB7E4[];
extern u8 gUnk_085FF274[];
extern u8 gUnk_0860FDD4[];
extern u8 gUnk_08617080[];
extern u8 gUnk_086180B4[];
extern struct Row gUnk_08617030[];

#define DMA3_SET(src, dst, ctrl) { volatile u32 *dma = (volatile u32 *)0x040000D4; dma[0] = (u32)(src); dma[1] = (u32)(dst); dma[2] = (ctrl); dma[2]; }

#define LOAD(src, ctrl, out, tiles, bytes)                      \
    DMA3_SET(src, 0x06010000 + gUnk_0300192C, ctrl);            \
    out = gUnk_03001930;                                        \
    gUnk_03001930 += tiles;                                     \
    gUnk_0300192C += bytes;


static inline u8 sub_08012D24_flag(void)
{
    u8 i = gUnk_03000058;
    struct Slot *s = &gUnk_08078900[i];

    if (i <= 2 && (s->x13 & 0x80))
        return 1;
    return 0;
}

void sub_08012D24(void)
{
    LOAD(0x08615C04, 0x84000200, gUnk_0300004E, 0x40, 0x800)
    LOAD(0x08615C04 + gUnk_08615BB4[1].x0 * 0x800, 0x84000200, gUnk_03000050, 0x40, 0x800)
    LOAD(0x08614764, 0x84000100, gUnk_03000052, 0x20, 0x400)
    if (sub_08012D24_flag() || gUnk_03000058 == 3) {
        LOAD(&gUnk_0860C344[gUnk_0860C0B4[gUnk_0300005E].x0 * 0x800], 0x84000200, gUnk_03000042, 0x40, 0x800)
        LOAD(&gUnk_0860A4B4[gUnk_0860A224[gUnk_0300005E].x0 * 0x400], 0x84000100, gUnk_03000044, 0x20, 0x400)
    } else {
        LOAD(&gUnk_08602F94[gUnk_08602D04[gUnk_0300005E].x0 * 0x800], 0x84000200, gUnk_03000042, 0x40, 0x800)
        LOAD(&gUnk_08601104[gUnk_08600E74[gUnk_0300005E].x0 * 0x400], 0x84000100, gUnk_03000044, 0x20, 0x400)
    }
    LOAD(&gUnk_08606A24[gUnk_08606794[gUnk_0300005E].x0 * 0x800], 0x84000200, gUnk_03000046, 0x40, 0x800)
    LOAD(&gUnk_085FB7E4[gUnk_085FB554[gUnk_0300005E].x0 * 0x800], 0x84000200, gUnk_03000048, 0x40, 0x800)
    LOAD(&gUnk_085FF274[gUnk_085FEFE4[gUnk_0300005E].x0 * 0x400], 0x84000100, gUnk_0300004C, 0x20, 0x400)
    LOAD(&gUnk_0860FDD4[gUnk_0860FB44[gUnk_0300005E].x0 * 0x400], 0x84000100, gUnk_0300004A, 0x20, 0x400)
    LOAD(&gUnk_08617080[gUnk_08617030[gUnk_03000060].x0 * 0x80], 0x84000020, gUnk_03000054[0], 4, 0x80)
    LOAD(&gUnk_086180B4[gUnk_08618064[gUnk_03000060].x0 * 0x80], 0x84000020, gUnk_03000054[1], 4, 0x80)
}
