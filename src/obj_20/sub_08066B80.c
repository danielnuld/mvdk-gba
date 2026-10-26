#include "gameworld.h"

extern u8 gUnk_03001D54;

u8 sub_08038DF4(u32, u32, u32, u16, u16, u32);
void sub_08039B64(u32 slot);

void sub_08066B80(struct Player *o)
{
    if (o->x0C & 1) {
        if (gUnk_03001D54 == 1) {
            sub_08038DF4(0xFF, 0x1A, 0, (o->x >> 8) + 0x10, 0x140, 0);
            sub_08038DF4(0xFF, 0x1C, 0, (o->x >> 8) + 0x30, 0x140, 0);
        } else {
            sub_08038DF4(0xFF, 0x1A, 0, (o->x >> 8) + 0x30, 0x140, 0);
            sub_08038DF4(0xFF, 0x1C, 0, (o->x >> 8) + 0x10, 0x140, 0);
        }
        sub_08038DF4(0xFF, 0x1B, 0, (o->x >> 8) + 0x20, 0x140, 0);
        sub_08038DF4(0xFF, 0xC8, 0, (o->x >> 8) + 0x20, (o->y >> 8) + 0x20, 0);
        gUnk_030006E0->x38 = 3;
        gUnk_030006E0->x0C = 0;
        sub_08039B64(o->x3D);
    }
}
