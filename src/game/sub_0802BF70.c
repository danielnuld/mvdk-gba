#include "global.h"

struct DmaNode {
    void (*x00)(u32);
    u8 x04;
    struct DmaNode *x08;
    struct DmaNode *x0C;
    u32 x10;
};

struct DmaList {
    u8 pad[0x68];
    struct DmaNode *x68;
};

extern struct DmaList gUnk_03000CB0;
extern u8 gUnk_04000005;

void sub_0802BF70(void)
{
    struct DmaNode *first = gUnk_03000CB0.x68;
    struct DmaNode *n;

    if (first != 0) {
        n = first;
        do {
            n->x00(n->x10);
            n = n->x0C;
        } while (n != 0);
        gUnk_03000CB0.x68 = first->x08;
        gUnk_04000005 = first->x04;
    }
}
