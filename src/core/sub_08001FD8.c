#include "global.h"

u8 *sub_080064A0(u8 *p);
s32 sub_08001CE0(s32 *pos, s32 idx, s32 *out);

struct Map {
    s32 head;
    u8 pad[0x4008];
    u16 l0[0x1000];
    u16 l1[0x1000];
    u16 l2[0x1000];
};

struct Tbl {
    u8 pad[0x108];
    u8 *obj[1];
};

extern struct Map *gUnk_0807820C;
extern struct Tbl *gUnk_08078210;
extern u8 gUnk_030008E8;

void sub_08001FD8(s32 *pos, s32 idx)
{
    u8 *obj = gUnk_08078210->obj[idx];
    u8 *e = sub_080064A0(obj);
    u8 *end = e + *(u16 *)(obj + 0x18) * 8;
    s32 v = sub_08001CE0(pos, idx, 0);

    if (v >= 0) {
        for (; e < end; e += 8) {
            s32 y = *(s16 *)(e + 6) + pos[1];
            s32 x = *(s16 *)(e + 4) + pos[0];
            s32 i = y * 0x40 + x;
            s32 j = (((y >> 5) << (gUnk_030008E8 + 5)) + (y & 0x1F)) * 0x20 + ((x >> 5) * 0x400 + (x & 0x1F));
            struct Map *m = gUnk_0807820C;

            m->l2[j] = *(u16 *)e;
            m->l1[i] = v;
        }
    }
}
