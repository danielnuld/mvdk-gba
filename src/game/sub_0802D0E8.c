#include "global.h"

struct Slot {
    s32 x00;
    u32 x04;
    struct Obj *x08;
};

struct Obj {
    u8 pad[8];
    u32 x08;
    u32 x0C;
};

struct Unk0170 {
    u8 pad[0x1C];
    struct Slot *x1C;
    s32 x20;
};

extern struct Unk0170 gUnk_03000170;

struct Slot *sub_08034854(u32 size);
struct Obj *sub_0802BA00();

void sub_0802D0E8(void)
{
    s32 i;
    struct Unk0170 *g = &gUnk_03000170;
    struct Unk0170 *h;

    if (g->x1C == 0) {
        g->x1C = sub_08034854(0x90);
        h = g;
        for (i = 0; i < 12; i++) {
            struct Slot *s = &h->x1C[i];
            struct Obj *o;

            s->x00 = -1;
            o = sub_0802BA00();
            s->x08 = o;
            o->x0C = 0;
            o->x08 = 0;
        }
        gUnk_03000170.x20 = -1;
    }
}
