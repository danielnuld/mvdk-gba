/* NONMATCHING: register allocation (-1 and 0 constants hoisted/spilled differently; loop base address in r8) . agent11: in the ROM the -1 is set in the loop body (not hoisted) and that register is reused for x20 after the loop, while the 0 is loop-hoisted and spilled around the call. A goto loop (no loop notes) gets the -1 part right (10 lines, only the 0 then is rematerialised); for/do/while all hoist both; a `v = -1` variable carried out of the loop: no */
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
    u32 off;
    struct Unk0170 *g = &gUnk_03000170;
    struct Unk0170 *h;

    if (g->x1C == 0) {
        g->x1C = sub_08034854(0x90);
        h = g;
        off = 0;
        for (i = 11; i >= 0; i--) {
            struct Slot *s = (struct Slot *)((u8 *)h->x1C + off);
            struct Obj *o;

            s->x00 = -1;
            o = sub_0802BA00();
            s->x08 = o;
            o->x0C = 0;
            o->x08 = 0;
            off += 12;
        }
        gUnk_03000170.x20 = -1;
    }
}
