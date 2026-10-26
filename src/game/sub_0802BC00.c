#include "global.h"

struct Ent {
    u8 pad[6];
    u16 x06;
    u8 pad2[4];
};
struct G {
    u8 pad[0x1C];
    u32 count;
    struct Ent *items;
};
struct Big {
    u8 pad[0x600C];
    u16 tbl[1];
};
extern struct G gUnk_03000C40;
extern struct Big *gUnk_0807820C;

u8 sub_0802BC00(u32 id)
{
    u16 v = gUnk_0807820C->tbl[id];
    struct Ent *e = gUnk_03000C40.items;
    struct Ent *end = e + gUnk_03000C40.count;
    for (; e < end; e++) {
        if (e->x06 == v)
            return e - gUnk_03000C40.items + 1;
    }
    return 1;
}
