#include "global.h"

struct FlashInfo {
    u32 x0;
    u32 x4;
};
extern struct FlashInfo *gUnk_03001F3C;

u32 sub_080746D0(u8 *p)
{
    u32 n = gUnk_03001F3C->x4;

    while (n != 0) {
        if (*p++ != 0xFF)
            break;
        n--;
    }
    return n;
}
