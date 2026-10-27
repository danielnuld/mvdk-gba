#include "global.h"

struct Q {
    u8 pad_000[0x108];
    u32 x108[7];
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

static inline void Draw(s32 i)
{
    u32 v = gUnk_030001C4->x8F8->x108[i];
    sub_080064D4(gUnk_0807CA40 + i * 8, v, gUnk_030001C4->xF4, 5);
}

void sub_0802E780(s32 a, s32 flag)
{
    if (flag) {
        Draw(5);
        Draw(6);
    } else {
        s32 i = (*(u32 *)(gUnk_0807CA98[a] + 0x30) & 0xF0) >> 4;
        s32 off = a * 4;
        Draw(0);
        Draw(1);
        Draw(i + 2);
        sub_08034CCC(*(u8 **)((u32)gUnk_0807CA98 + off) + 0x10, 0x2C, 0x8D, -1, 3);
    }
}
