/* NONMATCHING: control flow and literals match (goto loop, shared return 0 at the end); registers differ: ROM b/e/pr/s/i in r3/r7/r5/r0/r2 and &x4FB in r4 built as 0x4FA literal + 1, ours r4/r5/r7/r2/r3 with a separate 0x4FB literal
 * Round 7: tried (&b->x4FA)[1], u8 * offsets from b (0x4FA, 0x4FA + 1), a u8 *c = &b->x4FA local: the 0x4FB literal stays separate (74-86). */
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
    s32 pr = e->x1D;
    struct Elem **p = b->slots;
    s32 idx = -1;
    struct Elem *s;
    s32 i;

    if (b->x4FA <= b->x4FB) {
        idx = e - b->el;
        if (p[idx] == (struct Elem *)1)
            return 0;
    } else {
        i = 0;
        if (i < b->x4FB) {
            s = b->slots[i];
            if (s == 0) {
                idx = 0;
                goto store;
            }
        loop:
            if (s != (struct Elem *)1 && s->x1D < pr) {
                pr = s->x1D;
                idx = i;
            }
            i++;
            if (i >= b->x4FB)
                goto check;
            s = p[i];
            if (s != 0)
                goto loop;
            idx = i;
        }
    }
check:
    if (idx >= 0) {
        struct Elem **q;
store:
        q = &p[idx];
        s = *q;
        if (s != 0)
            s->x1D &= ~1;
        *q = e;
        e->x1D |= 1;
        return 1;
    }
    return 0;
}
