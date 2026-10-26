#include "obj19ctx.h"

extern struct Obj19Row gUnk_08665844[];
u8 sub_08038DF4(u32, u32, u32, u32, u32, u32);

void sub_0806B2E8(void)
{
    u8 i;
    u8 *c;
    u8 n;

    c = &gUnk_030006E4->x118;
    n = *c;
    if (n >= gUnk_08665844[7 - gUnk_030006E4->x00->x34].x00 - 1)
        *c = 0;
    else
        *c = n + 1;
    gUnk_030006E4->x114 = gUnk_08665844[7 - gUnk_030006E4->x00->x34].x04 + gUnk_030006E4->x118;
    for (i = 0; i < gUnk_030006E4->x114->x00; i++) {
        gUnk_030006E4->x113 = i;
        sub_08038DF4(0xFF, gUnk_030006E4->x114->x04[i].x00, -1, gUnk_030006E4->x114->x04[i].x02, 0, 0);
    }
}
