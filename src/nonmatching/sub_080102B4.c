/* NONMATCHING: registers only (ROM hoists the 03000058 address into sb and the tables into ip/r8, keeps slot in r5 and i in r4) */
#include "global.h"

struct E {
    u8 pad[0xC];
    u16 w0;
    u8 pad2[2];
    u8 x4, x5, x6;
    u8 flags;
};

struct Big {
    u8 x0;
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
    struct Big *p = (struct Big *)((u8 *)gUnk_08078900 + *gUnk_080788F4 * 0x37C);
    s16 i;

    if (gUnk_03000B80 == 0) {
        for (i = 0; i <= 5; i++) {
            struct E *e = (struct E *)((u8 *)p + (slot * 8 + i) * 8);
            e->w0 = gUnk_080784F8[slot][i];
            e->flags = 0;
            e->x5 = 0;
            e->x6 = 0;
            e->x4 = 0;
        }
        p->x0 = 5;
        sub_0800F84C(gUnk_03000058);
    } else if (gUnk_03000B80 == 1) {
        for (i = 0; i <= 5; i++) {
            struct E *e = (struct E *)((u8 *)p + (slot * 8 + i) * 8 + 0x180);
            e->w0 = gUnk_08078558[slot][i];
            e->flags = 0;
            e->x5 = 0;
            e->x6 = 0;
            e->x4 = 0;
        }
        p->x0 = 5;
        sub_0800F84C(gUnk_03000058);
    }
    if (gUnk_03000B50 == 1)
        sub_0802A164();
}
