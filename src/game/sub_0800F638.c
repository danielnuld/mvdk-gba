#include "global.h"

struct Ent {
    u8 pad[0xA];
    u8 x0A;
    u8 pad2[9];
};

struct Rec {
    u32 count;
    struct Ent *ents;
    u32 x8;
};

struct Tbl {
    u32 x0;
    struct Rec *recs;
};

struct Cur {
    struct Ent *e;
    u32 x4;
    u32 x8;
    void (*fn)(void);
    u16 x10;
    u16 x12;
    u32 x14;
    u32 x18;
    u8 x1C;
    u8 x1D[3];
    u32 x20;
};

extern struct Cur gUnk_03000B90;
extern struct Tbl gUnk_08B2D378;
extern u8 gUnk_0807C0E0[];

u32 sub_08071F64(u8);
u32 sub_08071F78(u8);
u8 *sub_08071F8C(u8);
void sub_08008238(void);
void sub_08008330(void);
void sub_08008600(void);
void sub_080086A4(void);

void sub_0800F638(s32 a, u32 b)
{
    s32 i;
    u8 *p;

    gUnk_03000B90.e = gUnk_08B2D378.recs[a].ents + b;
    gUnk_03000B90.x4 = gUnk_08B2D378.recs[a].x8;
    gUnk_03000B90.x18 = sub_08071F64(gUnk_03000B90.e->x0A);
    gUnk_03000B90.x14 = sub_08071F78(gUnk_03000B90.e->x0A);
    p = sub_08071F8C(gUnk_03000B90.e->x0A);
    for (i = 0; i < 3; i++)
        gUnk_03000B90.x1D[i] = p[i];
    gUnk_03000B90.x12 = a;
    gUnk_03000B90.x10 = b;
    gUnk_03000B90.x20 = 0;
    gUnk_03000B90.x8 = 0;
    gUnk_03000B90.fn = sub_08008238;
    if (b == 6) {
        gUnk_03000B90.x20 = 1;
    } else if (b == 7) {
        gUnk_03000B90.x20 = 2;
        if (a == 1)
            gUnk_03000B90.fn = sub_080086A4;
        else
            gUnk_03000B90.fn = sub_08008600;
    }
    if (a == 2) {
        gUnk_03000B90.x8 = (u32)gUnk_0807C0E0 + b * 8;
        gUnk_03000B90.fn = sub_08008330;
    }
}
