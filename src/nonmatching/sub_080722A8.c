/* NONMATCHING: logic right; ROM keeps b/e in r3/r7 with p in r6 and idx in r1, ours spills e to ip and p to r8 (register allocation) */
#include "../sound/snd.h"

struct Elem {
    u8 pad00[0x1D];
    u8 x1D;
    u8 pad1E[0x2E];
};

struct Eng {
    u8 pad00[4];
    struct Elem el[16];
    struct Elem *slots[13];
    u8 pad4F8[2];
    u8 x4FA;
    u8 x4FB;
};

u32 sub_080722A8(struct Eng *b, struct Elem *e)
{
    u8 pr = e->x1D;
    s32 idx = -1;
    struct Elem **p = b->slots;

    if (b->x4FA <= b->x4FB) {
        idx = e - b->el;
        if (p[idx] == (struct Elem *)1)
            return 0;
    } else {
        s32 i = 0;

        if (i < b->x4FB) {
            struct Elem *s = b->slots[0];

            if (s == 0) {
                idx = 0;
            } else {
                do {
                    if (s != (struct Elem *)1 && s->x1D < pr) {
                        pr = s->x1D;
                        idx = i;
                    }
                    i++;
                    if (i >= b->x4FB)
                        break;
                    s = p[i];
                    if (s == 0) {
                        idx = i;
                        break;
                    }
                } while (1);
            }
            goto store;
        }
    }
    if (idx < 0)
        return 0;
store:
    {
        struct Elem **q = &p[idx];
        struct Elem *s = *q;

        if (s != 0)
            s->x1D &= ~1;
        *q = e;
        e->x1D |= 1;
    }
    return 1;
}
