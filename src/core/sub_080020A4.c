#include "global.h"

u8 *sub_080064A0(u8 *p);

struct Map {
    s32 head;
    u8 pad[0x4008];
    u16 l0[0x1000];
    u16 l1[0x1000];
    u16 l2[0x1000];
};

extern struct Map *gUnk_0807820C;
extern u16 gUnk_03000E60;
extern u8 gUnk_030008E8;

void sub_080020A4(s32 *pos, u8 *obj)
{
    u8 *e = sub_080064A0(obj);
    u32 n = *(u16 *)(obj + 0x18) * 8;
    u8 *end = e + n;

    for (; e < end; e += 8) {
        s32 y = *(s16 *)(e + 6) + pos[1];
        s32 x = *(s16 *)(e + 4) + pos[0];
        s32 i = y * 0x40 + x;
        s32 j = (((y >> 5) << (gUnk_030008E8 + 5)) + (y & 0x1F)) * 0x20 + ((x >> 5) * 0x400 + (x & 0x1F));
        struct Map *m = gUnk_0807820C;

        m->l2[j] = gUnk_03000E60;
        m->l1[i] = 0;
        m->l0[i] = 0;
    }
}
