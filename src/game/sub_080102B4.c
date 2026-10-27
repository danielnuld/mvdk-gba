#include "global.h"

struct Ent {
    u16 w0;
    u8 pad[2];
    u8 x4, x5, x6;
    u8 flags;
};

struct Big {
    u8 x0;
    u8 pad[0xB];
    struct Ent a[48];
    struct Ent b[48];
    u8 pad2[0x70];
};

extern struct Big *gUnk_08078900;
extern u8 *gUnk_080788F4;
extern s8 gUnk_03000B80;
extern u8 gUnk_03000B50;
extern u8 gUnk_03000058;
extern u16 gUnk_080784F8[][8];
extern u16 gUnk_08078558[][7];

void sub_0800F84C(u8);
void sub_0802A164(void);

void sub_080102B4(u8 slot)
{
    struct Big *p = &gUnk_08078900[*gUnk_080788F4];
    s16 i;

    if (gUnk_03000B80 == 0) {
        for (i = 0; i <= 5; i++) {
            p->a[slot * 8 + i].w0 = gUnk_080784F8[slot][i];
            p->a[slot * 8 + i].flags = 0;
            p->a[slot * 8 + i].x5 = 0;
            p->a[slot * 8 + i].x6 = 0;
            p->a[slot * 8 + i].x4 = 0;
        }
        p->x0 = 5;
        sub_0800F84C(gUnk_03000058);
    } else if (gUnk_03000B80 == 1) {
        for (i = 0; i <= 5; i++) {
            p->b[slot * 8 + i].w0 = gUnk_08078558[slot][i];
            p->b[slot * 8 + i].flags = 0;
            p->b[slot * 8 + i].x5 = 0;
            p->b[slot * 8 + i].x6 = 0;
            p->b[slot * 8 + i].x4 = 0;
        }
        p->x0 = 5;
        sub_0800F84C(gUnk_03000058);
    }
    if (gUnk_03000B50 == 1)
        sub_0802A164();
}
