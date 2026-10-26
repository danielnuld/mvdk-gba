#include "player.h"

extern struct Player *gUnk_03001BD0;
extern u16 gUnk_0300074A;
extern u16 gUnk_0300074C;
extern u16 gUnk_03001720;
extern u16 gUnk_0300170C;
extern s16 gUnk_03000746;
extern s16 gUnk_03000748;
extern s16 gUnk_03000742;
extern s16 gUnk_03000744;

void sub_0806F490(void)
{
    gUnk_0300074A = (gUnk_03001BD0->x >> 7) - 0xF0;
    gUnk_0300074C = (gUnk_03001BD0->y >> 7) - 0xA0;
    if ((s16)gUnk_0300074A < 0)
        gUnk_0300074A = 0;
    else if (((s16)gUnk_0300074A >> 1) + 0xF0 >= (s16)gUnk_03001720)
        gUnk_0300074A = (gUnk_03001720 - 0xF0) * 2;
    if ((s16)gUnk_0300074C < 0)
        gUnk_0300074C = 0;
    else if (((s16)gUnk_0300074C >> 1) + 0xA0 >= (s16)gUnk_0300170C)
        gUnk_0300074C = (gUnk_0300170C - 0xA0) * 2;
    gUnk_03000746 = (s16)gUnk_0300074A >> 1;
    gUnk_03000748 = (s16)gUnk_0300074C >> 1;
    gUnk_03000742 = (gUnk_03001BD0->x >> 8) - gUnk_03000746;
    gUnk_03000744 = (gUnk_03001BD0->y >> 8) - gUnk_03000748;
}
