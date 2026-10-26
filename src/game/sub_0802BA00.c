#include "global.h"

struct Pool {
    u32 count;
    u32 *items;
};
extern struct Pool gUnk_03000C30;
extern void *sub_08034854(u32 size);

u32 *sub_0802BA00(void)
{
    u32 *r;
    u32 c;
    if (gUnk_03000C30.items == 0) {
        gUnk_03000C30.items = sub_08034854(0x1E0);
        gUnk_03000C30.count = 0;
    }
    c = gUnk_03000C30.count;
    if (c > 0x1D)
        return 0;
    r = gUnk_03000C30.items + c * 4;
    gUnk_03000C30.count = c + 1;
    r[3] = 0;
    return r;
}
