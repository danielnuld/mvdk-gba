#include "obj19.h"

struct Entry {
    u8 x00;
    u8 x01;
    u16 x02;
    u8 pad_04[4];
};

extern struct Entry gUnk_086656FC[];

void sub_0806C7CC(void)
{
    u8 i;

    for (i = 0; i < 6; i++) {
        gUnk_030006E4->x113 = i + 0x20;
        sub_08038DF4(0xFF, gUnk_086656FC[i].x00, -1, gUnk_086656FC[i].x02, 0, 0);
    }
}
