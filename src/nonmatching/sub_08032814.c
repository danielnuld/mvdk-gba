/* NONMATCHING: registers/spill slots only (o->x2E address as x32-4, e->x00 temp and the 0xFF7F mask register, e32 pointer reload); logic complete */
#include "global.h"

struct Obj {
    u8 pad_00[8];
    u32 x08;
    s32 x0C[13];
    u8 pad_40_[0];
};

struct Ent {
    u8 pad_00[8];
    u32 x08;
    s32 x0C[4];
    u8 pad_1C[0x10];
    u16 x2C;
    u16 x2E;
    u16 x30;
    u16 x32;
    u16 x34;
    u16 x36;
    u16 x38[4];
    s32 x40[4];
    u32 x50[4];
};

struct Slot {
    struct Ent *x00;
    u16 x04;
    u8 x06;
    u8 x07;
};

struct S {
    struct Slot e[4];
    u8 x20[4];
    u8 x24[4];
    u32 x28;
    u8 x2C;
    u8 x2D;
    s8 x2E;
    u8 x2F;
    u8 x30;
    u8 x31;
    u8 x32;
    u8 x33;
};

extern u16 gUnk_030012A4;
extern u16 gUnk_030012EC;
extern u32 gUnk_03000E88;
extern u16 gUnk_030012E4;
extern u16 gUnk_03001720;
extern u16 gUnk_0300170C;
extern u8 *gUnk_03000E70[];
extern u32 gUnk_03000E80;
extern u32 gUnk_03000E90;
extern u16 gUnk_03000E60;
extern struct { u8 pad[0x12]; s16 x12; } gUnk_03000B90;
extern u8 gUnk_030009D0;

#define BG(i) (*(volatile u16 *)(0x04000008 + (i) * 2))

void sub_0801B3C0(void);
u32 sub_08032E24(struct Ent *a, s32 start, s32 end);
void sub_08034790(void *a, s32 b, u32 c);
void sub_0801B3DC(struct Ent *h, s32 flag, s32 slot);
void sub_08004428(u32 a);
void sub_080041B8(struct Ent *a);
void sub_08006968(struct Ent *a);
void sub_08004634(u32 a);
void sub_08006388(void);
void sub_0802C0B8(struct Ent *a);
void sub_0802BCA4(struct Ent *a, u32 b);
void sub_08032E80(struct Ent *a);
void sub_08029CDC(u32 a, u32 b, u32 c);

u16 sub_08032814(struct S *o, u32 a)
{
    u16 ret = 0x1040;
    s32 i;
    struct Slot *e;
    struct Slot *q;
    struct Slot *r5;
    struct Ent *obj;
    volatile u16 *bg;
    u32 r7;
    struct Ent *t;
    struct Ent *u;

    gUnk_030012A4 = 0;
    gUnk_030012EC = 0;
    sub_0801B3C0();
    for (i = 0; i <= 3; i++) {
        struct Slot *e1 = &o->e[o->x20[i]];
        if (e1->x00 != 0) {
            volatile u16 *bg1;
            ret |= sub_08032E24(e1->x00, i, i + 1) << 8;
            bg1 = &BG(i);
            *bg1 = e1->x00->x38[i];
            if (o->x24[i] != 0) {
                *bg1 = (*bg1 & 0xFFFC) | ((o->x24[i] - 1) & 3);
            }
        }
    }
    for (i = 0; i <= 3; i++) {
        e = &o->e[i];
        if (e->x00 != 0 && e->x00->x08 != 0) {
            r7 = (u8)e->x04;
            r5 = &o->e[o->x20[e->x04]];
            bg = &BG(e->x04);
            if (r5->x00 == 0) {
                r5 = &o->e[i];
            }
            if (e->x07 != 0) {
                r7 = (u8)(e->x07 - 1);
                *bg = (*bg & 0xFFF3) | (e->x00->x38[r7] & 0xC);
            }
            t = e->x00;
            gUnk_03000E88 = (u32)t + t->x08;
            sub_08034790((u8 *)t + t->x08 + 4, r5->x00->x50[r7] + (t->x2C << 6), 1);
            *bg = (*bg & 0xFF7F) | (e->x00->x38[e->x04] & 0x80);
            if (e->x06 == 0) {
                sub_0801B3DC(e->x00, !(e->x00->x38[r7] & 0x80), r7);
            }
        }
    }
    e = &o->e[o->x20[o->x32]];
    obj = e->x00;
    if (obj != 0) {
        gUnk_030012E4 = obj->x2E;
        if (obj->x0C[o->x32] != 0) {
            if (obj->x0C[o->x32] > 0) {
                u8 *t = (u8 *)obj + obj->x0C[o->x32];
                gUnk_03001720 = *(u16 *)(t + 4);
                gUnk_0300170C = *(u16 *)(t + 6);
                gUnk_030012A4 = (s8)gUnk_03000E70[1][8];
                gUnk_030012EC = (s8)gUnk_03000E70[1][0xC];
            }
        }
    }
    if (o->x28 != 0) {
        struct Ent *a0 = o->e[o->x20[o->x2C]].x00;
        struct Ent *b0 = o->e[o->x20[o->x2D]].x00;

        gUnk_03000E80 = a0->x40[o->x2C];
        gUnk_03000E90 = a0->x40[o->x2C - 1];
        gUnk_03000E60 = b0->x2C;
        if ((b0->x38[0] & 0x80) == 0) {
            gUnk_03000E60 <<= 1;
        }
        if (o->x33 & 2) {
            sub_08004428(o->x28);
            sub_080041B8(b0);
            sub_08006968(b0);
            sub_08004634(1);
        } else {
            sub_08006388();
        }
    }
    sub_0802C0B8(o->e[o->x30].x00);
    sub_0802BCA4(o->e[o->x2F].x00, a);
    if (o->x2E >= 0) {
        sub_08032E80(o->e[o->x2E].x00);
    }
    if (o->x33 & 1) {
        obj = o->e[o->x31].x00;
        if (obj != 0) {
            if (gUnk_03000B90.x12 != 2 || (gUnk_030009D0 & 0x10)) {
                sub_08029CDC(obj->x30, obj->x32, obj->x34);
            } else {
                sub_08029CDC(obj->x30 | 0x40, obj->x32, obj->x34);
            }
        }
    }
    return ret;
}
