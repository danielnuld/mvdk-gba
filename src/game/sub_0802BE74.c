#include "global.h"

struct S {
    u32 x00;
    u32 x04;
    u16 x08;
    u16 pad0A;
    u32 x0C;
    u32 x10;
};
extern struct S gUnk_03000C90;

void sub_0802BE74(void)
{
    if (gUnk_03000C90.x08 <= 1) {
        if (gUnk_03000C90.x08 == 1) {
            if (gUnk_03000C90.x04 == gUnk_03000C90.x0C)
                gUnk_03000C90.x04 = gUnk_03000C90.x10;
            else
                gUnk_03000C90.x04 = gUnk_03000C90.x0C;
        }
        gUnk_03000C90.x08 = 0;
    }
}
