#include "global.h"

struct Q { u8 pad[0x108]; u32 x108[1]; };
struct Sd {
    u8 pad[0xF4];
    u8 xF4[0x8F8 - 0xF4];
    struct Q *x8F8;
};
struct Pair { u32 a; u32 b; };

extern struct Sd *gUnk_030001C4;
extern struct Pair gUnk_0807CA40[];
void sub_080064D4(void *a, u32 b, void *c, u32 d);

void sub_0802ED74(s32 i)
{
    u32 v = gUnk_030001C4->x8F8->x108[i];

    sub_080064D4(&gUnk_0807CA40[i], v, gUnk_030001C4->xF4, 5);
}
