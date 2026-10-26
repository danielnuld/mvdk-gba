#include "global.h"

struct Q {
    s32 x00;
    s32 x04;
    s32 x08;
    s32 x0C;
};

struct E {
    s32 x00;
    u8 x04;
    struct Q *x08;
};

struct G {
    struct {
        s32 cur;
        s32 next;
    } a[3];
    s32 x18;
    struct E *x1C;
    s32 x20;
};
extern struct G gUnk_030001E8;
extern u8 gUnk_03001A38;

void sub_080310A8(struct E *e, s32 state);

void sub_08030F50(void)
{
    struct E *e;
    struct E *end;
    if (gUnk_03001A38 != 1) {
        e = gUnk_030001E8.x1C;
        end = e + 7;
        for (; e < end; e++) {
            s32 st = e->x00;
            if (st == -1)
                continue;
            if (st == 2) {
                e->x00 = -1;
                continue;
            }
            if (e->x04 != 0) {
                e->x04 = e->x04 - 1;
            } else {
                struct Q *q = e->x08;
                q->x08 += gUnk_030001E8.x18;
                if (q->x08 == *(s32 *)((u8 *)&gUnk_030001E8 + 4 + st * 8)) {
                    sub_080310A8(e, 2);
                } else {
                    e->x04 = *(u8 *)((u8 *)q->x08 + 0xC);
                }
            }
        }
    }
}
