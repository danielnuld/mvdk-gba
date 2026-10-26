#include "global.h"

struct DmaNode {
    u32 x00;
    u8 x04;
    struct DmaNode *x08;
    struct DmaNode *x0C;
    u32 x10;
};

struct DmaList {
    struct DmaNode nodes[5];
    u8 pad[0x64 - 5 * 0x14];
    s32 x64;
    struct DmaNode *x68;
    struct DmaNode *x6C;
};

extern struct DmaList gUnk_03000CB0;

void sub_0802BFC0(u32 arg, u32 fn, u32 line)
{
    u32 same = 0;
    struct DmaNode *prev;
    struct DmaNode *head;
    struct DmaNode *cur;
    struct DmaNode *n;

    if (line > 0x9F)
        return;
    prev = 0;
    head = gUnk_03000CB0.x6C;
    cur = head;
    if (head != 0) {
        do {
            if (cur->x04 >= line) {
                if (cur->x04 <= line + 2) {
                    if (cur->x00 == fn)
                        return;
                    same = 1;
                    break;
                }
                if (cur->x04 > line)
                    break;
            }
            prev = cur;
            cur = cur->x08;
        } while (cur != head);
    }
    n = (struct DmaNode *)((u8 *)&gUnk_03000CB0 + gUnk_03000CB0.x64 * 0x14);
    gUnk_03000CB0.x64++;
    n->x04 = line;
    n->x00 = fn;
    n->x10 = arg;
    n->x0C = 0;
    if (same) {
        while (cur->x0C != 0)
            cur = cur->x0C;
        cur->x0C = n;
    } else {
        if (prev == 0)
            gUnk_03000CB0.x6C = n;
        else
            prev->x08 = n;
        n->x08 = cur;
    }
}
