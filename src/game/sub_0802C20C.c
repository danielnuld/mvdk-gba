#include "global.h"

struct Ent {
    u32 x00;
    u16 x04;
    u16 x06;
};

struct Cur {
    u8 pad[0x10];
    s16 x10;
};

struct Frame {
    u16 x00;
    u16 x02;
    u32 x04;
};

extern u32 gUnk_0300015C;
extern u16 gUnk_03000D38;
extern u32 gUnk_03000D34;
extern u8 gUnk_03000D3C;
extern u8 gUnk_03000160;
extern u8 gUnk_03000161;
extern u32 gUnk_030009C0;
extern s8 gUnk_03000B80;
extern u16 gUnk_03000164;
extern struct Frame *gUnk_03000168;
extern struct Cur gUnk_03000B90;
extern u16 gUnk_030009E0;
extern u16 gUnk_03000D40;
extern struct Ent gUnk_0807C0E0[];
extern struct Ent gUnk_0807C098[];
extern struct Ent gUnk_0807C0D0[];
extern struct Ent gUnk_0807C0D8[];
extern struct Ent gUnk_0807C028[];

void sub_0802C20C(void)
{
    struct Ent *tbl;
    u16 *dst;

    gUnk_0300015C = 0;
    gUnk_03000D38 = 0x5A;
    gUnk_03000D34 = 0;
    gUnk_03000D3C = 0;
    gUnk_03000160 = 0;
    gUnk_03000161 = 0;
    if (gUnk_030009C0 - 5 <= 1) {
        dst = &gUnk_03000164;
        tbl = gUnk_0807C0E0;
        goto idx;
    }
    if (gUnk_03000B80 == 1) {
        dst = &gUnk_03000164;
        tbl = gUnk_0807C098;
        goto idx;
    }
    if (gUnk_03000B80 == 2) {
        gUnk_03000164 = gUnk_0807C0D0->x04;
        gUnk_03000168 = (struct Frame *)gUnk_0807C0D0->x00;
    } else if (gUnk_03000B80 == 3) {
        gUnk_03000164 = gUnk_0807C0D8->x04;
        gUnk_03000168 = (struct Frame *)gUnk_0807C0D8->x00;
    } else {
        dst = &gUnk_03000164;
        tbl = gUnk_0807C028;
idx:
        *dst = tbl[gUnk_03000B90.x10].x04;
        gUnk_03000168 = (struct Frame *)tbl[gUnk_03000B90.x10].x00;
    }
    gUnk_030009E0 = gUnk_03000168[gUnk_03000160].x02;
    gUnk_03000D40 = gUnk_030009E0 >> 3;
    gUnk_03000160++;
}
