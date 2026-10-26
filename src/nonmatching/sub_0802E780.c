/* NONMATCHING: CSE keeps the 0x8F8 offset in a callee-saved register; ROM reloads it from the pool at each use */
#include "global.h"

struct Q {
    u8 pad_000[0x108];
    u32 x108[4];
    u32 x118;
    u32 x11C;
    u32 x120;
};

struct P {
    u8 pad_000[0xF4];
    u8 xF4[0x804];
    struct Q *x8F8;
};

extern struct P *gUnk_030001C4;
extern u8 gUnk_0807CA40[];
extern u8 **gUnk_0807CA98;

void sub_080064D4(u8 *, u32, u8 *, u32);
void sub_08034CCC(u8 *, u32, u32, s32, u32);

void sub_0802E780(s32 a, s32 flag)
{
    if (flag) {
        sub_080064D4(gUnk_0807CA40 + 0x28, gUnk_030001C4->x8F8->x11C, gUnk_030001C4->xF4, 5);
        sub_080064D4(gUnk_0807CA40 + 0x30, gUnk_030001C4->x8F8->x120, gUnk_030001C4->xF4, 5);
    } else {
        s32 i = (*(u32 *)(gUnk_0807CA98[a] + 0x30) & 0xF0) >> 4;
        sub_080064D4(gUnk_0807CA40, gUnk_030001C4->x8F8->x108[0], gUnk_030001C4->xF4, 5);
        sub_080064D4(gUnk_0807CA40 + 8, gUnk_030001C4->x8F8->x108[1], gUnk_030001C4->xF4, 5);
        i += 2;
        sub_080064D4(gUnk_0807CA40 + i * 8, gUnk_030001C4->x8F8->x108[i], gUnk_030001C4->xF4, 5);
        sub_08034CCC(gUnk_0807CA98[a] + 0x10, 0x2C, 0x8D, -1, 3);
    }
}
