#include "global.h"

struct Cell {
    u16 v;
    u8 pad_02[2];
    u8 x04;
    u8 x05;
    u8 x06;
    u8 x07;
};

struct Ctx {
    u8 x00;
    u8 pad_01[3];
    u32 x04;
    u32 x08;
    struct Cell a[48];
    struct Cell b[48];
    struct Cell c[2];
    struct Cell g1[6];
    struct Cell g2[6];
};

extern struct Ctx *gUnk_08078900;
extern u8 gUnk_03000058;
extern u8 gUnk_03000B50;

void sub_0800F84C(s32 a);
void sub_08014D08(void);
void sub_0802A164(void);

void sub_08011098(void)
{
    struct Ctx *c = gUnk_08078900 + gUnk_03000058;
    s16 i;
    s16 j;
    s32 k;

    c->x00 = 5;
    c->x04 = 0xF000FFEF;
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 6; j++) {
            c->a[i * 8 + j].x07 = 0xC0;
            c->b[i * 8 + j].x07 = 0xC0;
        }
        c->g1[i].x07 = 0xC0;
        c->g2[i].x07 = 0xC0;
        c->g1[i].x05 = 1;
        c->g1[i].x06 = 1;
        c->g1[i].x04 = 1;
        c->g2[i].x05 = 1;
        c->g2[i].x06 = 1;
        c->g2[i].x04 = 1;
        k = i * 8 + j;
        c->a[k].x07 = 0xC6;
        k++;
        c->a[k].x07 = 0xC6;
        c->c[0].x07 = 0xC0;
        c->c[1].x07 = 0xC0;
    }
    sub_0800F84C(gUnk_03000058);
    sub_08014D08();
    if (gUnk_03000B50 == 1)
        sub_0802A164();
}
