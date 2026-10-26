#include "global.h"

struct Item {
    u8 pad[0xC];
    u8 x0C;
};
struct Ref {
    u32 pad[2];
    struct Item *x08;
};
struct Ent {
    u32 x00;
    u8 x04;
    u8 pad05[3];
    struct Ref *x08;
};
struct Tbl {
    struct Item *item;
    u32 pad;
};
struct G {
    struct Tbl t[3];
    u32 x18;
    u32 x1C;
    struct Ent *x20;
};
extern struct G gUnk_03000C40;

void sub_0802BC64(u8 n, u32 k)
{
    struct Ent *e = (struct Ent *)((u8 *)gUnk_03000C40.x20 + n * 12);
    if (e->x00 != k) {
        struct Item *it;
        e->x00 = k;
        e->x08->x08 = it = gUnk_03000C40.t[k].item;
        e->x04 = it->x0C;
    }
}
