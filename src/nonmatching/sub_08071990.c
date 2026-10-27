/* NONMATCHING: same insns, but ROM hoists the 0/1/4 constants of the voice setup before the (a & 4) load and keeps its two setup tails apart; n/found zero reg differs
 * Tried: x00 written 1 | (b | ...), x08/x0C store order swapped, a goto into one shared tail (301 lines); the setup + call + return as a static inline taking (v, def, flags, c, d, e, f): 216 lines, worse.
 * Round 7: constants as variables (z = 0; o = 1;) set at the head of each setup arm, function- or block-scoped: 188 lines. */
#include "../sound/snd.h"

extern struct SndDef gUnk_08B3A4E0[];

void sub_08071E7C(u32, u32);
void sub_080738D4(void *, s32);

s32 sub_08071990(u32 id, u8 a, u8 b, u8 c, u8 d, u32 e, s32 f)
{
    struct SndV *sel = 0;
    struct SndM *m = gUnk_03001F10;
    u32 n = m->count;
    u32 found = 0;
    struct SndDef *def = &gUnk_08B3A4E0[id];
    struct SndV *vp;
    struct SndV *v;
    u32 pr;
    u32 i;
    u32 h;

    if (b > 0xF)
        b = def->x12;
    if (!(m->flags & 0x10)) {
        c = 0x40;
        d = 0;
    }
    if (def->x00 == 1) {
        sub_08071E7C(b, 0);
        return -1;
    }
    b = (b & 0xF) << 4;
    pr = b;
    vp = m->v;
    if (f == 0) {
        f = def->x08;
    } else if (f > 0) {
        f = (u32)(f * def->x08) >> 13;
    } else if (f < 0) {
        f = -f;
    }
    e = (def->x10 * e) >> 7;
    if (a & 0x18) {
        for (i = 0; i < n; i++, vp++) {
            v = vp;
            if (v->x00 & 3) {
                u32 p = v->x00 & 0xF0;

                if (v->x10 == def) {
                    if ((u8)(a & 8) == 0)
                        return vp->x04;
                    sel = v;
                    break;
                } else if (found == 0 && p < pr) {
                    pr = p;
                    sel = v;
                }
            } else if (found == 0) {
                sel = v;
                found = 1;
            }
        }
        if (sel == 0)
            return -1;
        v = sel;
        v->x10 = def;
        v->x00 = b | (a & 4) | 1;
        v->x01 = c;
        v->x02 = d;
        v->x03 = e;
        v->x08 = 0;
        v->x0C = (f << 14) >> 14;
        h = gUnk_03001F10->x0C;
        v->x04 = h & 0x7FFFFFFF;
        gUnk_03001F10->x0C = h + 1;
        sub_080738D4(PLAYER, v - gUnk_03001F10->v);
        return v->x04;
    } else {
        for (i = 0; i < n; i++, vp++) {
            if (vp->x00 & 3) {
                u32 p = vp->x00 & 0xF0;

                if (p < pr) {
                    pr = p;
                    sel = vp;
                }
            } else {
                sel = vp;
                break;
            }
        }
        if (sel == 0)
            return -1;
        v = sel;
        v->x10 = def;
        v->x00 = b | a | 1;
        v->x01 = c;
        v->x02 = d;
        v->x03 = e;
        v->x08 = 0;
        v->x0C = (f << 14) >> 14;
        h = gUnk_03001F10->x0C;
        v->x04 = h & 0x7FFFFFFF;
        gUnk_03001F10->x0C = h + 1;
        sub_080738D4(PLAYER, v - gUnk_03001F10->v);
        return v->x04;
    }
}
