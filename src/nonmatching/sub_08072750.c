/* NONMATCHING: only difference left: ROM re-zero-extends c (lsls/lsrs #0x18) before `cmp lo, c`; an s8 c gives the same pair with asrs. The embedded (c = s->x33) and byte-level x02 nibble ops fixed the ip/r7 allocation. */
#include "../sound/snd.h"

struct Tr {
    u16 x00;
    u8 x02;
    u8 pad03;
    u16 x04;
};

struct Pat {
    struct {
        u16 a;
        u16 b;
    } e[12];
    u8 x30;
    u8 x31;
    u8 pad32;
    u8 x33;
    u8 x34;
    u8 x35;
    u16 w[1];
};

void sub_08072750(struct Tr *t, struct Pat *s, u32 flag)
{
    u8 lo;
    u8 c;

    if (t->x00 & 1)
        return;
    lo = t->x02 & 0xF;
    if (flag == 0 && (s->x35 & 2) && lo == s->x31)
        return;
    if (t->x04 == s->e[t->x02 >> 4].a) {
        t->x02 = (t->x02 & 0xF0) | (t->x02 >> 4);
        lo = t->x02 & 0xF;
        if (s->x35 & 4) {
            if (lo != s->x34)
                goto next;
            t->x02 = (t->x02 & 0xF0) | (c = s->x33);
            t->x04 = s->e[t->x02 & 0xF].a;
            if (lo != c)
                goto next;
            t->x02 = (t->x02 << 4) | (t->x02 & 0xF);
        } else {
            t->x02 = ((lo + 1) << 4) | (t->x02 & 0xF);
        }
next:
        t->x00 = s->e[lo].b << 8;
        if ((t->x02 >> 4) == s->x30)
            t->x00 |= 1;
    } else {
        t->x00 += s->w[lo] * 2;
        t->x04++;
    }
}
