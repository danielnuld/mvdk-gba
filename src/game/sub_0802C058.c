#include "global.h"

struct DmaNode {
    u32 x00;
    u8 x04;
};

struct DmaList {
    u8 pad[0x68];
    struct DmaNode *x68;
    struct DmaNode *x6C;
};

extern struct DmaList gUnk_03000CB0;
extern u8 gUnk_04000005;

void sub_0802C058(void)
{
    struct DmaNode *n = gUnk_03000CB0.x6C;

    gUnk_03000CB0.x68 = n;
    if (n != 0)
        gUnk_04000005 = n->x04;
    else
        gUnk_04000005 = 0;
}
