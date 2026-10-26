#include "global.h"

struct Rec {
    u32 sum;
    u16 len;
    u16 flag;
    u16 d[1];
};

u8 sub_0802F12C(struct Rec *p)
{
    u16 *s = &p->len;
    u16 *e;
    u32 sum;
    u32 f = p->flag;

    e = s;
    if (f == 0) e = (u16 *)((u8 *)p + 0x34);
    e = (u16 *)((u8 *)e + ((p->len >> 1) << 1));
    sum = 1;
    for (; s < e; s++) sum += *s;
    if (p->sum != sum) return 0;
    return 1;
}
