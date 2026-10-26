#include "global.h"

struct Obj {
    u32 x00;
    s32 x04;
    u16 x08;
    u16 x0A;
    u16 x0C;
    u16 x0E;
    u32 x10;
};

extern struct Obj *gUnk_03000300;
extern struct Obj *gUnk_03000304;
extern const u8 gUnk_08251EC0[];
extern const u8 gUnk_0854301C[];

void *sub_08034854(u32 size);

void sub_08037230(void)
{
    struct Obj *o;
    struct Obj **dst;

    dst = &gUnk_03000300;
    *dst = o = sub_08034854(0x14);
    o->x0C = 0;
    o->x0E = gUnk_08251EC0[1];
    o->x00 = -0x3F00;
    o->x04 = 0x38;
    o->x08 = 0xF1;
    o->x0A = 0x200;
    gUnk_03000304 = o =sub_08034854(0x14);
    o->x0C = 0;
    o->x0E = gUnk_0854301C[1];
    o->x00 = -0x2000;
    o->x04 = 0x58;
    o->x08 = 0x2E1;
    o->x0A = 0x150;
}
