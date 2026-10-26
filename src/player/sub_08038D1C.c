#include "global.h"

struct ObjDesc {
    u8 pad[4];
    u16 x04;
    u8 pad06[0xA];
    u8 x10;
    u8 pad11[0x13];
};

struct WorldSet {
    struct ObjDesc *x00;
    u32 x04;
    u16 x08;
};

struct Unk03000B90 {
    u8 pad[0x12];
    s16 x12;
};

extern s8 gUnk_03000B80;
extern struct Unk03000B90 gUnk_03000B90;
extern struct WorldSet gUnk_080B512C[];
extern struct WorldSet gUnk_080B5174;
extern struct WorldSet gUnk_080B5180;
extern struct ObjDesc gUnk_08706FC8[];

struct ObjDesc *sub_08038D1C(u8 type)
{
    struct WorldSet *w;
    s16 i;

    if (gUnk_03000B80 == 4) {
        w = &gUnk_080B5174;
    } else if (gUnk_03000B80 == 5) {
        w = &gUnk_080B5180;
    } else {
        w = &gUnk_080B512C[gUnk_03000B90.x12];
    }
    if (type <= 0x31) {
        for (i = 0; i < 16; i++) {
            if (gUnk_08706FC8[i].x04 == type)
                return &gUnk_08706FC8[i];
        }
        for (i = 0; i < w->x08; i++) {
            if (w->x00[i].x04 == type)
                return &w->x00[i];
        }
    } else {
        for (i = 0; i < w->x08; i++) {
            if (w->x00[i].x04 == type)
                return &w->x00[i];
        }
    }
    return 0;
}
