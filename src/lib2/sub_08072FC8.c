#include "mus.h"

void sub_08072750(void *, void *, u32);
void sub_0807282C(struct Trk *);
extern void (*gUnk_08B3A004[])(struct Trk *, s32, s32);

void sub_08072FC8(struct Mus *p, s32 a, s32 b)
{
    u32 n = p->x4FA;
    s32 mask = *(u8 *)&p->x4FC;
    u32 i;
    struct Trk *t;
    s32 saved;
    u32 c;

    if (gUnk_03000820 != 0) {
        for (i = 0; i < n; i++) {
            t = &p->t[i];
            if (t->x3C != 0 && t->x26 != 0
             && (((mask >> i) & 1) == 0 || (c = t->x18) != 0x26 || (u32)gUnk_03000824 >= t->x1A)) {
                saved = t->x2D;
                if (!(gUnk_03001F10->x01 & 0x10))
                    t->x2D = 0x20;
                gUnk_03001F28 = t;
                gUnk_03001EFC(t, a, b, gUnk_03000820 == 0);
                t->x2D = saved;
            }
        }
    } else {
        for (i = 0; i < n; i++) {
            t = &p->t[i];
            if (t->x3C != 0 && t->x26 != 0) {
                if (((mask >> i) & 1) == 0) {
                    u8 *inst;
                    s8 *u;
                    s8 *v;
                    s8 tmp;

                    t->x26 = t->x28;
                    u = &t->x24;
                    tmp = *u;
                    v = &t->x2C;
                    *v = tmp;
                    inst = t->x3C;
                    if (inst[0xC9] & 1)
                        sub_08072750(t, inst + 0x94, t->x32 & 1);
                    inst = t->x3C;
                    if (inst[0x119] & 1)
                        sub_08072750((u8 *)t + 8, inst + 0xE4, t->x32 & 1);
                    t->x28 = t->x26;
                    *u = *v;
                    saved = t->x2D;
                    if (!(gUnk_03001F10->x01 & 0x10))
                        t->x2D = 0x20;
                    gUnk_03001F28 = t;
                    gUnk_03001EFC(t, a, b, gUnk_03000820 == 0);
                    t->x2D = saved;
                } else {
                    s8 *u;
                    s8 *v;
                    s8 tmp;

                    c = t->x18;
                    t->x26 = t->x28;
                    u = &t->x24;
                    tmp = *u;
                    v = &t->x2C;
                    *v = tmp;
                    sub_0807282C(t);
                    t->x28 = t->x26;
                    *u = *v;
                    gUnk_08B3A004[c](t, a, b);
                }
            }
        }
    }
}
