/* NONMATCHING: matches only with register asm("rN") pins (kept below); needs a pin-free form The pin is r3 = 0x68 set at entry for the header-size compare (cmp r1, r3; bls). Pin-free tries, all folded to cmp #0x68 (same in the twin sub_0802BE18): the inline taking n as u32/s32 parameter (also modified inside), u32/const/static/static const/register locals, n < x (gives mov r0,#0x68; cmp r0,r1; bcs, not at entry), sizeof/offsetof/pointer-difference forms. */
#include "global.h"

struct Pkg {
    u32 flags;
    u8 pad[0x64];
    u32 x68;
};
struct Rec {
    u16 x00;
    u16 x02;
};
struct Ent12 {
    u32 a;
    u32 b;
    u16 c;
    u16 pad;
};
struct G90 {
    u32 x00;
    u32 x04;
    u16 x08;
    u16 x0A;
    u32 x0C;
    u32 x10;
    u32 x14;
    void (*x18)(void *, void *, u32, u32);
};
struct G70 {
    u32 x00;
    u32 x04;
    u32 x08;
    u32 x0C;
    u32 x10;
    u32 x14;
    u32 x18;
};
extern struct G90 gUnk_03000C90;
extern struct G70 gUnk_03000C70;
extern u8 sub_08001840[];
extern u8 gUnk_08001760[];
extern u8 gUnk_0800169C[];
extern struct Rec gUnk_0807BA58;
extern u32 gUnk_0807BB30[];
extern u8 gUnk_03001730[];
extern void *sub_08034854(u32 size);
extern void CpuSet(void *src, void *dst, u32 ctrl);

static inline u32 check(struct Pkg *p)
{
    register u32 n asm("r3") = 0x68;

    if (p == NULL)
        return 0;
    if ((s32)p->flags >= 0)
        return 0;
    if ((p->flags & 0x7FFFFFFF) <= n)
        return 0;
    if (p->x68 == 0)
        return 0;
    if (*(u16 *)((u8 *)p + p->x68 + 2) == 0)
        return 0;
    return 1;
}

void sub_0802BCA4(struct Pkg *p, u32 flag)
{
    struct Rec *q;
    u32 size;
    u32 i;
    volatile u32 z;
    u16 h[1];
    u16 *hp;
    u32 *d;
    struct Ent12 *s;
    u32 off;
    u8 *buf;

    if (check(p)) {
        q = (struct Rec *)((u8 *)p + p->x68);
    } else {
        if (flag == 0) {
            gUnk_03000C90.x18 = 0;
            gUnk_03000C90.x08 = 4;
            return;
        }
        q = &gUnk_0807BA58;
    }
    size = (u32)sub_08001840 - (u32)gUnk_08001760;
    buf = sub_08034854(size);
    gUnk_03000C90.x18 = (void *)buf;
    if (flag)
        CpuSet(gUnk_08001760, buf, (size << 10) >> 11);
    else
        CpuSet(gUnk_0800169C, buf, (size << 10) >> 11);
    gUnk_03000C90.x14 = (u32)sub_08034854(q->x02 * 16 + 1);
    hp = h;
    for (i = 0; (s32)i < 2; i++)
        (&gUnk_03000C90.x0C)[i] = (u32)sub_08034854(0x1C8);
    z = 0;
    CpuSet((void *)&z, (void *)gUnk_03000C90.x14, q->x02 * 4 | 0x05000000);
    for (i = 0; (s32)i < q->x02; i++) {
        u32 *dst = (u32 *)(gUnk_03000C90.x14 + i * 16);
        s = (struct Ent12 *)((u8 *)q + 4) + i;
        dst[0] = s->a;
        *(u16 *)&dst[3] = s->c;
        dst[1] = s->b;
    }
    gUnk_03000C70.x18 = q->x02;
    gUnk_03000C70.x14 = gUnk_03000C90.x14;
    off = q->x00;
    gUnk_03000C70.x00 = gUnk_0807BB30[off];
    *hp = 0;
    CpuSet(hp, gUnk_03001730, 0x01000008);
    gUnk_03000C70.x08 = (u32)&((u32 *)gUnk_03001730)[off];
    gUnk_03000C70.x0C = (u32)&((u16 *)gUnk_03001730)[off * 2 + 1];
    gUnk_03000C70.x04 = 0x04000005;
    gUnk_03000C90.x00 = gUnk_03000C70.x00;
    gUnk_03000C90.x04 = gUnk_03000C90.x10;
    gUnk_03000C90.x08 = 3;
    gUnk_03000C90.x0A = 1;
    if (gUnk_03000C90.x18)
        gUnk_03000C90.x18(&gUnk_03000C90, &gUnk_03000C70, 0, 0);
}
