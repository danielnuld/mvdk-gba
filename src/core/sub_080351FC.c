#include "global.h"

struct Ent {
    s16 x00;
    s16 x02;
    u8 pad04[2];
    u16 x06;
    u8 pad08[4];
    u32 x0C;
    u32 x10;
    u32 x14;
    u32 x18;
    s16 x1C;
    s16 x1E;
    s16 x20;
    u8 pad22[2];
    s16 x24;
    u8 pad26[2];
    s32 x28;
};

struct Ctx {
    u8 *src;
    u32 x04;
    u32 x08;
    u32 x0C;
    u16 *x10;
    u8 x14;
    u8 x15;
    u8 x16;
    u8 pad17;
    u16 x18;
    u8 pad1A[2];
    struct Ent *x1C;
    s32 x20;
    u32 x24;
    u16 x28;
    u16 x2A;
};
extern struct Ctx gUnk_03001770;

void sub_08034FB0(struct Ent *e, s32 a, s32 b, u16 *p);

void sub_080351FC(s32 i, s32 a, s32 b, u16 *p)
{
    sub_08034FB0(gUnk_03001770.x1C + i, a, b, p);
}
