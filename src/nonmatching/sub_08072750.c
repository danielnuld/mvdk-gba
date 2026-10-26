/* NONMATCHING: logic right; ROM holds 0xF0 in ip across both nibble merges and keeps the old byte in r7, ours rematerialises 0xF0 (register allocation) */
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
    u32 b, c, hi, lo;
    u8 m;

    if (t->x00 & 1)
        return;
    b = t->x02;
    lo = b & 0xF;
    if (flag == 0 && (s->x35 & 2) && lo == s->x31)
        return;
    hi = b >> 4;
    if (t->x04 == s->e[hi].a) {
        m = (b & 0xF0) | hi;
        t->x02 = m;
        lo = m & 0xF;
        if (s->x35 & 4) {
            if (lo != s->x34)
                goto next;
            c = s->x33;
            m = (m & 0xF0) | c;
            t->x02 = m;
            t->x04 = s->e[m & 0xF].a;
            if (lo != (u8)c)
                goto next;
            t->x02 = (m << 4) | (m & 0xF);
        } else {
            t->x02 = ((lo + 1) << 4) | lo;
        }
next:
        t->x00 = s->e[lo].b << 8;
        if ((t->x02 >> 4) == s->x30)
            t->x00 |= 1;
    } else {
        t->x00 += s->w[lo] * 2;
        t->x04 = t->x04 + 1;
    }
}
