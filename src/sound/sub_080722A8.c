#include "snd.h"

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
                do { idx = 0; } while (0);
                goto store;
            }
        loop:
            if (s != (struct Elem *)1 && s->x1D < pr) {
                do { pr = s->x1D; } while (0);
                idx = i;
            }
            i++;
            if (i >= b->x4FB)
                goto check;
            do { s = p[i]; } while (0);
            if (s != 0)
                goto loop;
            do { idx = i; } while (0);
        }
    }
check:
    if (idx >= 0) {
        struct Elem **q;
        struct Elem *o;
store:
        q = (struct Elem **)(idx * 4 + (u32)p);
        o = *q;
        if (o != 0)
            o->x1D &= ~1;
        *q = e;
        e->x1D |= 1;
        return 1;
    }
    return 0;
}
