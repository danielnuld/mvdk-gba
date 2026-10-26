#include "mus.h"

void sub_08072368(struct Mus *);
void sub_08072FC8(struct Mus *, s32, s32);
extern s32 gUnk_03001F24;

s32 sub_080736A0(struct Mus *p, s32 a, s32 b)
{
    struct Hdr *h = p->x00;
    s32 sub;
    s32 beat;
    u8 *tbl;
    u32 *e;

    if (p->x4F2 < 0)
        return b;
    goto body;
rewind:
    p->x4F0 = 0xFFFF;
    p->x4F2 = h->x36;
    goto next;
body:
    sub = p->x504;
    beat = p->x500;
    tbl = h->x44;
    if (sub == 0 && beat == 0) {
        if (p->x4F0 != p->x4F2)
            p->x4E4 = (u32)h + h->x284[tbl[p->x4F2]].x04;
        p->x4F0 = p->x4F2;
        p->x4F4 = p->x4F6;
        p->x4F6++;
    }
    e = &h->x284[tbl[p->x4F0]].x00;
    if ((u32)p->x4F6 >= *e) {
        p->x4F6 = 0;
        do {
            p->x4F2++;
            if (p->x4F2 >= h->x34) {
                if (p->x4EE & 1)
                    goto rewind;
                p->x4F2 = 0xFFFE;
                break;
            }
        } while (tbl[p->x4F2] >= h->x3A);
    }
next:
    gUnk_03001F24 = p->x4E8;
    if (sub == 0 && beat == 0)
        sub_08072368(p);
    if (sub + b >= p->x50C)
        b = p->x50C - sub;
    gUnk_03000824 = beat;
    gUnk_03000820 = sub;
    sub_08072FC8(p, a, b);
    p->x4E8 = gUnk_03001F24;
    sub += b;
    if (sub >= p->x50C) {
        sub = 0;
        beat++;
        if (beat >= p->x4EC)
            beat = 0;
    }
    p->x504 = sub;
    p->x500 = beat;
    return b;
}
