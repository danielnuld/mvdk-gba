#include "global.h"

u8 *sub_080064A0(u8 *p);

struct Map {
    s32 head;
    u8 pad[0x4008];
    u16 l0[0x1000];
};

struct Obj {
    u8 pad0[4];
    u8 type;
    u8 pad1[5];
    u8 x0A;
    u8 pad2[0xD];
    u16 count;
};

extern struct Map *gUnk_0807820C;

void sub_08001BA4(s32 *pos, struct Obj *o)
{
    u32 kind = 0x10;
    u32 mode = 0;
    u8 *e;
    u8 *end;

    if (o->type == 1) {
        kind = 4;
        mode = 1;
    } else if (o->type == 0x25) {
        kind = 3;
        mode = 1;
    } else if (o->type == 2) {
        kind = 5;
    } else if (o->type == 0x1B) {
        kind = 1;
    } else if ((u8)(o->type - 0x28) <= 1) {
        kind = 4;
    } else if (o->type == 0x2A) {
        kind = 2;
    } else if (o->type == 0x18) {
        if (o->x0A == 3) {
            kind = 8;
            mode = 3;
        }
    } else if (o->type == 0x19) {
        if (o->x0A == 3) {
            kind = 9;
            mode = 3;
        }
    } else if (o->type == 0x1A) {
        if (o->x0A == 3) {
            kind = 10;
            mode = 3;
        }
    } else if (o->type == 0xB) {
        kind = 0xD;
    } else if (o->type == 0xA) {
        kind = 0xC;
    } else if (o->type == 0x2B) {
        kind = 6;
    } else if (o->type == 0x23) {
        kind = 0x187;
        mode = 2;
    } else if (o->type == 0) {
        kind = 0;
        mode = 1;
    } else if (o->type == 0x39 || o->type == 0x3B) {
        kind = 0xD;
    } else if (o->type == 0x3A || o->type == 0x3C) {
        kind = 0xC;
    } else {
        kind = 0x10;
        mode = 1;
    }
    e = sub_080064A0((u8 *)o);
    end = e + o->count * 8;
    for (; e < end; e += 8) {
        u32 k = kind;
        s32 y;
        s32 x;
        s32 i;

        if (*(s16 *)(e + 6) != 0 && mode == 0)
            k = 0xE;
        if (mode == 3 && *(u16 *)(e + 6) != 0)
            k = 0x10;
        if (mode == 2 && *(u16 *)(e + 6) != 1)
            k = 0x10;
        y = *(s16 *)(e + 6) + pos[1];
        x = *(s16 *)(e + 4) + pos[0];
        i = y * 0x40 + x;
        gUnk_0807820C->l0[i] = k;
    }
}
