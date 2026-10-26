#include "snd.h"

u32 sub_080715B8(struct SndV *v, u32 a, u32 b)
{
    struct MixArg m;
    struct SndDef *d = v->x10;
    u32 end = d->x00 << 14;
    s32 vol = (v->x03 * v->x02) >> 7;
    u8 f;
    u32 lp, e;
    s32 l, r;

    l = 0x80 - v->x01;
    l = (l >> 1) + 0x40;
    r = (v->x01 >> 1) + 0x40;
    l = (l * vol) >> 7;
    r = (r * vol) >> 7;
    l = gUnk_08B3A0A8[l];
    r = -gUnk_08B3A0A8[r];
    m.x00 = a;
    m.x04 = d->x04;
    m.x08 = v->x08 + 0x1000;
    m.x0C = v->x0C;
    f = v->x00 & 4;
    lp = f;
    if (f) {
        e = d->x18;
        m.x10 = e << 14;
        lp = (e - d->x14) << 15;
    } else
        m.x10 = end;
    m.x14 = lp;
    m.x18 = b;
    m.x1C = l;
    m.x20 = r;
    gUnk_03001EE4(&m);
    m.x08 += -0x1000;
    return m.x08;
}
