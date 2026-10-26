#include "global.h"

extern u16 gUnk_080784F8[][8];
extern u16 gUnk_08078558[][7];

void sub_08010DEC(u8 *p)
{
    s16 i;
    s16 j;

    p[0] = 5;
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 8; j++) {
            u16 *d = (u16 *)(p + (i * 8 + j) * 8 + 0xC);
            *d = gUnk_080784F8[i][j];
        }
        for (j = 0; j < 7; j++) {
            u16 *d = (u16 *)(p + (i * 8 + j) * 8);
            u16 v = gUnk_08078558[i][j];
            d[0xC6] = v;
        }
    }
    *(u16 *)(p + 0x30C) = 0;
    *(u16 *)(p + 0x314) = 0;
}
