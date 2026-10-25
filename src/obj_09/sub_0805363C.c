#include "player.h"

extern s16 gUnk_030012E4;

void sub_08039B64(u8 index);

void sub_0805363C(struct Player *p)
{
    if ((p->y >> 8) >= gUnk_030012E4)
        sub_08039B64(p->x3D);
}
