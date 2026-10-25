#include "player.h"

extern u32 gUnk_03001A1C;

void sub_08039B64(u8 index);

void sub_08053824(struct Player *p)
{
    if (p->x0C & 1) {
        gUnk_03001A1C |= 0x800;
        sub_08039B64(p->x3D);
    }
}
