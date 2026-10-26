#include "snd.h"

u32 sub_080715B8(struct SndV *, u32, u32);
void sub_08073914(void *, s32);

void sub_080714B8(struct SndV *v, u32 a, u32 b)
{
    struct MixArg m;
    u32 end = v->x10->x00 << 14;
    s32 vol = (v->x03 * (0x80 - v->x02)) >> 7;
    s32 l, r;
    u32 pos;
    u8 f;

    r = v->x01;
    l = 0x80 - r;
    r = (r * vol) >> 7;
    l = (l * vol) >> 7;
    if (v->x02 > 4) {
        pos = sub_080715B8(v, a, b);
        if (vol == 0) {
            if (pos >= end)
                v->x00 = 0;
            else
                v->x08 = pos;
            return;
        }
    }
    {
        struct SndDef *d = v->x10;
        u32 lp, e;

        l = gUnk_08B3A0A8[l];
        r = gUnk_08B3A0A8[r];
        m.x00 = a;
        m.x04 = d->x04;
        m.x08 = v->x08;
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
        v->x08 = m.x08;
        if (m.x08 >= end) {
            v->x00 = 0;
            sub_08073914(PLAYER, v - gUnk_03001F10->v);
        }
    }
}
