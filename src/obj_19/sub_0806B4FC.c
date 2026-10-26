#include "obj19ctx.h"

extern struct Player *gUnk_030019AC;
u8 sub_08038DF4(u32, u32, u32, u32, u32, u32);

u32 sub_0806B4FC(void)
{
    u32 r = 0;
    struct Obj19Ctx *g = gUnk_030006E4;

    if (g->x00->x04 > 7) {
        if (g->x1B0 != 0) {
            if (gUnk_030019AC->x04 == 0x1E4) {
                r = 0x10;
            } else if (g->x1B1 != 0) {
                r = 0x40;
            }
        } else {
            if (gUnk_030019AC->y <= 0x7FFF || gUnk_030019AC->x > 0x2100) {
                r = 0x20;
            } else if (gUnk_030019AC->x <= 0x1EFF) {
                r = 0x10;
            } else {
                g->x1B0 = 1;
                sub_08071990(0xF5, 0xC, 0x10, 0x40, 0, 0x80, 0);
                sub_08038DF4(0xFF, 0x27, 0, 0x10, 0x90, 0);
                sub_08038DF4(0xFF, 0x27, 0, 0x18, 0x90, 0);
                sub_08038DF4(0xFF, 0x27, 0, 0x20, 0x90, 0);
                sub_08038DF4(0xFF, 0x27, 0, 0x28, 0x90, 0);
                sub_08038DF4(0xFF, 0x27, 0, 0x30, 0x90, 0);
                sub_08038DF4(0xFF, 0x27, 0, 0x38, 0x90, 0);
            }
        }
    }
    return r;
}
