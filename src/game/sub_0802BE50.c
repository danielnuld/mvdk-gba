#include "global.h"

struct Hook {
    u8 pad[0x18];
    void (*fn)(void *, void *, u32, u32);
};
extern struct Hook gUnk_03000C90;
extern u8 gUnk_03000C70[];

void sub_0802BE50(void)
{
    if (gUnk_03000C90.fn != 0)
        gUnk_03000C90.fn(&gUnk_03000C90, gUnk_03000C70, 0, 0);
}
