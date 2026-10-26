/* NONMATCHING: z fills are separate volatile u16 locals (matches the stores through hoisted pointers); second loop indexes ent[i + 1]. Left: the ROM hoists &z1..&z5 before the first loop with more register pressure (0x01000012 kept in r8, &z4/&z5 spilled, 0x108 not hoisted out of loop 1), and keeps a dead `ldrb x09; subs #1` (k) that ours drops */
#include "global.h"

struct Ent {
    u8 pad_00[4];
    u8 type;
    u8 pad_05[3];
    u8 x08;
    u8 x09;
};

struct W1 {
    u8 pad_00[4];
    u32 count;
    u8 pad_08[0x100];
    u32 ent[1];
};

struct P {
    u8 pad_00[0x70];
    s32 x70;
};

extern struct W1 *gUnk_08078210;
extern u8 *gUnk_0807820C;
extern s32 gUnk_030008C8[];
extern s16 gUnk_03001720;
extern s16 gUnk_0300170C;
extern u32 gUnk_0300092C;
extern u32 gUnk_03000928;
extern u8 gUnk_03000900[];
extern u32 gUnk_030008EC;
extern u32 gUnk_030008D0;
extern u32 gUnk_03000000;
extern u8 gUnk_080B51BC;
extern u8 gUnk_03000940[];
extern void *gUnk_03000924;
extern u8 gUnk_030008E8;

void CpuSet(const void *src, void *dst, u32 control);
void sub_08034790(void *src, void *dst, u32 c);
void sub_0802BB20(struct Ent *e, s32 d);
void sub_0802D0BC(struct Ent *e, s32 d);
void sub_08031070(struct Ent *e, s32 d);
void sub_080310D4(struct Ent *e, s32 d);
void sub_08071408(struct Ent *e, s32 d);

void sub_080041B8(struct P *p)
{
    volatile u16 z0;
    volatile u16 z1;
    volatile u16 z2;
    volatile u16 z3;
    volatile u16 z4;
    volatile u16 z5;
    volatile u32 found = 0;
    u32 i;
    struct Ent *e;
    struct W1 *w;
    u32 k;

    sub_08034790((u8 *)p + p->x70, gUnk_08078210, 0);
    i = 0;
    if (found < gUnk_08078210->count) {
        do {
            w = gUnk_08078210;
            w->ent[i] = (u32)w + (w->ent[i] + 0x108);
            i++;
        } while (i < w->count);
    }
    gUnk_030008C8[0] = gUnk_03001720 / 16;
    gUnk_030008C8[1] = gUnk_0300170C / 16;
    gUnk_0300092C = 0;
    gUnk_03000928 = 0;
    z0 = 0;
    CpuSet(&z0, gUnk_03000900, 0x01000012);
    gUnk_030008EC = -1;
    gUnk_030008D0 = 0;
    z1 = 0;
    CpuSet(&z1, gUnk_0807820C + 0x600C, 0x01001000);
    z2 = 0;
    CpuSet(&z2, gUnk_0807820C + 0x800C, 0x01001000);
    z3 = 0;
    CpuSet(&z3, gUnk_0807820C + 0xA00C, 0x01001000);
    gUnk_03000000 = gUnk_080B51BC;
    z4 = 0;
    CpuSet(&z4, gUnk_03000940, 0x01000012);
    z5 = 0;
    CpuSet(&z5, gUnk_03000924, 0x01000002);
    for (i = 0; i < gUnk_08078210->count; i++) {
        e = (struct Ent *)gUnk_08078210->ent[i];
        if (e->x08 != 0) {
            k = e->x09 - 1;
            if (e->type == 0x23)
                sub_0802BB20(e, gUnk_08078210->ent[i + 1] - (u32)e);
            if (e->type == 0x2B)
                sub_0802D0BC(e, gUnk_08078210->ent[i + 1] - (u32)e);
            if (e->type == 0x25)
                sub_08031070(e, gUnk_08078210->ent[i + 1] - (u32)e);
        }
        if ((u8)(e->type - 0x42) < 2 || e->type == 0x4C)
            sub_080310D4(e, gUnk_08078210->ent[i + 1] - (u32)e);
        if ((u8)(e->type - 0x3D) < 5 && found == 0) {
            sub_08071408(e, gUnk_08078210->ent[i + 1] - (u32)e);
            found = 1;
        }
    }
    *(s32 *)(gUnk_0807820C + 0xC00C) = (((gUnk_03001720 + 0xFF) >> 8) << 5) * (((gUnk_0300170C + 0xFF) >> 8) << 5);
    gUnk_030008E8 = (gUnk_03001720 + 0xFF) >> 8;
    if (gUnk_030008E8 != 0)
        gUnk_030008E8 = gUnk_030008E8 - 1;
}
