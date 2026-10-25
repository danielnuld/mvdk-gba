/* NONMATCHING: loop constants (movs r2/r3) hoisted before the pool loads, and an extra movs r0,#0 after the strb */
#include "player.h"

struct Unk08056FD8e {
    u32 x00;
    u32 x04;
    u16 x08;
    u16 x0A;
    u16 x0C;
    u16 x0E;
    u8 x10;
    u8 x11;
    u8 pad_12[2];
};

struct Unk08056FD8 {
    u8 pad_00[0x30];
    void *x30;
};

extern u8 gUnk_03001C34;
extern u32 gUnk_03001BE8;
extern u16 gUnk_03001C00;
extern struct Unk08056FD8e *gUnk_03001C18;
void sub_08056774(void *p);

void sub_08056FD8(struct Unk08056FD8 *o)
{
    s32 i;
    u32 off = 0;
    for (i = 0x1F; i >= 0; off += 0x14, i--) {
        struct Unk08056FD8e *e = (struct Unk08056FD8e *)(off + (u32)gUnk_03001C18);
        e->x00 = 0;
        e->x04 = 0;
        e->x08 = 0;
        e->x0A = 0;
        e->x0C = 0;
        e->x0E = 0;
        e->x11 = 0;
        ((struct Unk08056FD8e *)(off + (u32)gUnk_03001C18))->x10 = 0;
    }
    gUnk_03001C34 = 0;
    gUnk_03001BE8 = 0;
    gUnk_03001C00 = 0;
    sub_08056774(o->x30);
}
