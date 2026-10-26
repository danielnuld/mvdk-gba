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

void CpuSet(void *src, void *dst, u32 ctrl);
u32 sub_08034928(u8 *dst, u32 a, u32 b, u32 c, s32 d, s32 e, s32 f, s32 g, u32 h);
void sub_08034FB0(struct Ent *e, s32 a, s32 b, u16 *p);

void sub_08035108(u16 *p)
{
    s32 i;
    struct Ent *e;

    for (i = 0, e = gUnk_03001770.x1C; i < gUnk_03001770.x20; i++, e++) {
    s32 mul = gUnk_03001770.x15 * e->x20;
    u8 *dst = (u8 *)0x06010000 + e->x06;
    u32 r;

    if (e->x14 == e->x10) {
        u16 z;
        u16 *zp = &z;

        *zp = 0;
        CpuSet(zp, dst, (((s32)e->x28 / 2) & 0x1FFFFF) | 0x1000000);
    }
    r = sub_08034928(dst, e->x14, e->x18, 0, e->x24, e->x1C, e->x1E, mul, e->x0C);
    e->x14 = e->x18;
    e->x1C = r;
    e->x1E = r >> 16;
    sub_08034FB0(e, e->x00, e->x02, p);
    }
    gUnk_03001770.x2A = *p;
}
