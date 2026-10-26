#include "global.h"

struct Ref {
    u32 pad[2];
    u32 x08;
};
struct Ent {
    u32 x00;
    u8 x04;
    u8 pad05;
    u16 x06;
    struct Ref *x08;
};
struct Tbl {
    u32 a;
    u32 b;
};
struct G {
    struct Tbl t[3];
    u32 x18;
    u32 x1C;
    struct Ent *x20;
};
extern struct G gUnk_03000C40;
void sub_0802BC64(u8 n, u32 k);

void sub_0802BAA0(void)
{
    struct Ent *e;
    struct Ent *end;
    if (gUnk_03000C40.x20 != 0) {
        e = gUnk_03000C40.x20;
        end = e + gUnk_03000C40.x1C;
        for (; e < end; e++) {
            u32 k = e->x00;
            if (k != 0) {
                if (e->x04 != 0)
                    e->x04--;
                else {
                    u32 v = e->x08->x08 + gUnk_03000C40.x18;
                    e->x08->x08 = v;
                    if (v == gUnk_03000C40.t[k].b) {
                        sub_0802BC64(e - gUnk_03000C40.x20, 0);
                        continue;
                    }
                    e->x04 = *(u8 *)(v + 0xC);
                }
            }
        }
    }
}
