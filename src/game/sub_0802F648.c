#include "global.h"

struct E {
    s32 x0;
    s32 x4;
    s32 x8;
    u8 d[8];
};

struct TE {
    u8 pad[7];
    u8 x7;
};

struct T {
    s32 n;
    struct TE ent[1];
};

struct P {
    struct E e[4];
    struct T *x50;
};

extern struct P *gUnk_03000DE8;
extern u8 gUnk_03000DDC;
extern u8 gUnk_03000DE4;
extern u8 gUnk_03000DE0;
extern u8 gUnk_03000DF0;
extern u8 gUnk_03000DEC;
extern u8 gUnk_03000DD4;
extern s32 gUnk_03000B54;
extern s32 gUnk_03000B44;
extern u8 gUnk_03001BA0;
extern struct E *gUnk_03000DD8;
extern s32 gUnk_03000B4C;
extern s32 gUnk_03000B6C;
extern struct E *gUnk_03000E54;
extern u8 gUnk_03000DD0;
extern u8 gUnk_03000DF8;
extern u8 gUnk_03000B80;

void CpuSet(void *src, void *dst, u32 ctrl);
s32 sub_0802F5C0(s32 n);
u32 sub_0801095C(u32 a, u32 b, u32 c);
void sub_0802FB18(u8 *buf, u32 n);

void sub_0802F648(struct P *p, struct T *t)
{
    s32 i;
    struct E *tot = NULL;
    s32 sum = 0;
    volatile u16 z;

    gUnk_03000DE8 = p;
    gUnk_03000DDC = 0;
    gUnk_03000DE4 = 0;
    gUnk_03000DE0 = gUnk_03000DF0 = 0;
    gUnk_03000DEC = 1;
    gUnk_03000DD4 = 0;
    z = 0;
    CpuSet((void *)&z, p, 0x0100002A);
    p->x50 = t;
    for (i = 0; i < p->x50->n; i++) {
        struct TE *ent = &p->x50->ent[i];
        struct E *q = &p->e[i];

        switch (ent->x7) {
        case 0:
            q->x0 = sub_0802F5C0(gUnk_03000B54) * 100;
            break;
        case 2:
            q->x0 = q->x0 + sub_0802F5C0(gUnk_03000B44) * 100;
            break;
        case 1:
            q->x0 = q->x0 + gUnk_03001BA0 * 100;
            break;
        case 3:
            gUnk_03000DD8 = tot = q;
            tot->x0 = gUnk_03000B4C + gUnk_03000B6C;
            break;
        case 4:
            gUnk_03000E54 = q;
            q->x0 = (u16)sub_0801095C(gUnk_03000DD0, gUnk_03000DF8, gUnk_03000B80);
            break;
        }
        if ((u8)(ent->x7 - 3) > 1) sum += q->x0;
        q->x4 = q->x0;
        sub_0802FB18(q->d, q->x0);
    }
    if (tot != NULL) {
        tot->x4 += sum;
        tot->x8 = tot->x4;
    }
}
