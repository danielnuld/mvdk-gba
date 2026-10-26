#include "global.h"

struct Unk08031740 {
    s32 x00;
    s32 x04;
    s32 x08;
    s32 x0C;
};

struct Unk03000B90 {
    u8 pad_00[0x20];
    u32 x20;
};

struct Map {
    u8 pad_00[0x400C];
    u16 t[1];
};

extern struct Map *gUnk_0807820C;
extern u8 gUnk_03001B54;
extern struct Unk03000B90 gUnk_03000B90;

u32 sub_08031740(struct Unk08031740 *r)
{
    u32 y = (r->x04 >> 11) << 6;
    u32 yEnd = (r->x0C >> 11) << 6;
    u32 x = r->x00 >> 11;
    u32 w = r->x08 >> 11;

    if (w > 0x3F) {
        w = 0x3F;
    }
    if (yEnd > 0xFBF) {
        yEnd = 0xFC0;
    }
    for (; y <= yEnd; y += 0x40) {
        u32 i = y + x;
        u32 end = y + w;
        if (i <= end) {
            u32 m = (u32)gUnk_0807820C;
            u8 *fl = &gUnk_03001B54;
            u32 k = i * 2 + 0x400C;
            u16 *t = (u16 *)(k + m);
            for (; i <= end; t++, i++) {
                if (*t == 0xF) {
                    if (gUnk_03000B90.x20 & 2) {
                        *fl = 1;
                        return 0;
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}
