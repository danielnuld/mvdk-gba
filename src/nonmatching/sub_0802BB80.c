/* NONMATCHING: body block is laid out before the return-0 block (ROM: bne to body after ret0); registers otherwise right */
#include "global.h"

struct Ent {
    u32 x00;
    u8 x04;
    u8 pad05;
    u16 x06;
    u32 *x08;
};
struct G {
    u32 first;
    u8 pad[0x18];
    u32 x1C;
    struct Ent *x20;
};
extern struct G gUnk_03000C40;
extern void *sub_08034854(u32 size);
extern void CpuSet(void *src, void *dst, u32 ctrl);
u32 *sub_0802BA00(void);

u32 *sub_0802BB80(u8 a, u8 b, u16 c)
{
    u32 *r = (u32 *)gUnk_03000C40.x20;
    struct Ent *e;
    u16 z;
    if (r == 0) {
        void *m = sub_08034854(0x54);
        gUnk_03000C40.x20 = m;
        z = 0;
        CpuSet(&z, m, 0x0100002A);
        gUnk_03000C40.x1C = 0;
    }
    if (gUnk_03000C40.x1C <= 6 && (r = sub_0802BA00()) != 0) {
        e = gUnk_03000C40.x20 + gUnk_03000C40.x1C;
        gUnk_03000C40.x1C++;
        e->x04 = 0;
        e->x00 = 0;
        e->x08 = r;
        e->x06 = c;
        r[0] = a;
        r[1] = b;
        r[2] = gUnk_03000C40.first;
        return r;
    }
    return 0;
}
