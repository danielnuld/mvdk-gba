#include "global.h"

struct Ent {
    u32 x00;
    u32 x04;
    u32 x08;
    u32 x0C;
};
struct Pool {
    u32 count;
    struct Ent *items;
};
extern struct Pool gUnk_03000C30;
void sub_080064D4(struct Ent *e, u32 v, u32 a, u32 b);

void sub_0802BA38(u32 a, u32 b, u32 c, u32 d)
{
    struct Ent *p;
    struct Ent *end;
    if (gUnk_03000C30.items != 0) {
        p = gUnk_03000C30.items;
        end = p + gUnk_03000C30.count;
        for (; p < end; p++) {
            if (p->x08 != p->x0C) {
                sub_080064D4(p, p->x08, a, b);
                sub_080064D4(p, p->x08, c, d);
                p->x0C = p->x08;
            }
        }
    }
}
