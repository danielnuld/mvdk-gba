/* NONMATCHING: only the entry differs: the ROM computes isNeg = idx >> 31 into r0 (an output reload) then ip; ours shifts r7 in place (idx dies there, reload reuses it), which shifts the next two reload scratch regs (r2/r1 vs r1/r2)
 * Round 7: idx dies at the shift, so the output reload reuses r7; "if (idx < 0)" after "isNeg = (u32)idx >> 31" gives the ROM lsrs r0 + mov ip (idx stays live) but then the test is cmp r7 (18 lines). Tried: isNeg u8/s32, idx < 0 forms, statement/assignment-in-if forms, do-while(0), a separate local for e->x3E (58).
 * Round 8: still 16; idx = e->x3E written to read old idx (+ idx - idx, ^=, * 0) folds; isNeg = idx < 0 ? 1 : 0 / isNeg = 0; if (idx < 0) isNeg = 1 same; a volatile x3E read 18; do/while(0) hill-climb on the first 7 statements (levels 0-2) found nothing below 16. */
#include "player.h"

struct Item {
    u8 x0;
    u8 x1;
    u8 pad[0x22];
};

struct A {
    u8 pad[0xC];
    struct Item *x0C;
    struct OamData *x10;
};

struct Entry {
    u32 x00;
    s16 x04;
    s16 x06;
    u16 x08;
    u16 x0A;
    u8 x0C;
    u8 x0D;
    u8 pad0E[2];
    struct A *x10;
    s16 x14;
    u16 x16;
    u32 x18;
    u8 pad1C[2];
    s16 x1E;
    u8 pad20[8];
};

struct B {
    s32 n;
    u32 x4[7];
};

struct Ent {
    struct A *x00;
    u8 pad04[4];
    u16 x08;
    u16 x0A;
    u8 pad0C[2];
    u16 x0E;
    u8 pad10[4];
    struct Entry *x14;
    struct OamData oam;
    u32 x20;
    u32 x24;
    s32 x28;
    s32 x2C;
    s32 x30;
    s32 x34;
    s16 x38;
    s16 x3A;
    s16 x3C;
    s16 x3E;
    s16 x40;
    s16 x42;
    u32 x44;
};

extern u8 gUnk_03001BC8;
extern s32 gUnk_030001CC;
extern struct B gUnk_0807D1F0[][2][6];
extern struct Entry gUnk_0807CB68[];
extern s8 gUnk_03000DD4;

void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_08031A64(s32 a, s32 b, s32 c);
void sub_0802FC24(s32 a, s32 b);

void sub_0802FCDC(struct Ent *e, s32 kind, s32 idx, s32 cnt)
{
    u32 isNeg;
    s32 w;

    struct Entry *t;

    isNeg = (u32)idx >> 31;

    if (isNeg) e->x3C = 0;
    idx = e->x3E;
    if (cnt >= 0) e->x40 = cnt;
    else cnt = e->x40;
    e->x28 = e->x20;
    e->x2C = e->x24;
    e->x30 = 0;
    e->x34 = 0;
    if (kind == 0x35) {
        struct B *b = &gUnk_0807D1F0[gUnk_03001BC8][gUnk_030001CC][idx];

        kind = b->x4[e->x3C];
        if (!isNeg) e->x3C++;
        if (e->x3C >= b->n) e->x3C = 0;
    } else if (kind == 0x33) {
        return;
    } else if (kind == 0x34) {
        e->x38 = 1;
        e->x3A = 0;
        return;
    }
    t = &gUnk_0807CB68[kind];
    if (t->x16 & 0x100) {
        if (gUnk_03000DD4 == 0) {
            e->x38 = 1;
            e->x3A = 0;
            return;
        }
    }
    w = 0;
    if (!(t->x16 & 0xF0)) {
        s32 n;

        e->x00 = t->x10;
        n = t->x0C;
        if (w < n) {
            struct Item *p = t->x10->x0C;

            do {
                w += p->x1;
                p++;
                n--;
            } while (n != 0);
        }
        e->oam = *t->x10->x10;
        if (t->x16 & 1) {
            e->oam.hFlip = !e->oam.hFlip;
        }
    }
    if (t->x14 >= 0) w = t->x14;
    if (isNeg) w = 0;
    e->x38 = w;
    e->x3A = 0;
    e->x28 += t->x08 << 8;
    e->x2C += t->x0A << 8;
    {
        s32 v;
        s32 d;

        if (t->x0D != 0) {
            v = ((0xF0 - cnt * t->x0D) >> 1) + idx * t->x0D; v += t->x04;
        } else {
            v = t->x04;
        }
        v <<= 8; d = v - e->x28;
        d >>= t->x1E;
        e->x20 = e->x28 + d;
        if (w != 0 && !(t->x16 & 0x400)) {
            e->x30 = d / w;
        } else {
            e->x30 = 0;
            e->x28 = e->x20;
        }
        e->x24 = t->x06 << 8;
        d = e->x24 - e->x2C;
        if (w != 0 && !(t->x16 & 0x400)) {
            e->x34 = d / w;
        } else {
            e->x34 = 0;
            e->x2C = e->x24;
        }
    }
    e->x0A = 0;
    e->x08 = e->x00->x0C->x1;
    e->x44 = t->x18;
    e->x14 = t;
    e->x0E = 0;
    if (!(t->x16 & 2)) e->x0E = 1;
    if (t->x00 != 0xFFFF) sub_08071990(t->x00, 8, 0x10, 0x40, 0, 0x80, 0);
    if (t->x16 & 0x800) {
        s16 *p = &e->x42;

        sub_08031A64(*p, e->x28 >> 8, e->x2C >> 8);
        sub_0802FC24(*p, 0);
    }
}
