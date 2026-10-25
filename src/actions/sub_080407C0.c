#include "player.h"

extern s32 gUnk_03001954;
extern s32 gUnk_03001A04;
extern s32 gUnk_03001948;
extern s32 gUnk_030019E0;
extern s16 gUnk_03001720;  /* level width, px */
extern s16 gUnk_0300170C;  /* level height, px */

/* keeps two 240x160 views (x, y in 8.8) inside the level */
void sub_080407C0(void)
{
    if (gUnk_03001954 < 0)
        gUnk_03001954 = 0;
    if (gUnk_03001A04 < 0)
        gUnk_03001A04 = 0;
    if ((gUnk_03001954 >> 8) + 0xF0 >= gUnk_03001720)
        gUnk_03001954 = (gUnk_03001720 - 0xF0) << 8;
    if ((gUnk_03001A04 >> 8) + 0xA0 >= gUnk_0300170C)
        gUnk_03001A04 = (gUnk_0300170C - 0xA0) << 8;
    if (gUnk_03001948 < 0)
        gUnk_03001948 = 0;
    if (gUnk_030019E0 < 0)
        gUnk_030019E0 = 0;
    if ((gUnk_03001948 >> 8) + 0xF0 >= gUnk_03001720)
        gUnk_03001948 = (gUnk_03001720 - 0xF0) << 8;
    if ((gUnk_030019E0 >> 8) + 0xA0 >= gUnk_0300170C)
        gUnk_030019E0 = (gUnk_0300170C - 0xA0) << 8;
}
