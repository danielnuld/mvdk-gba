#include "global.h"

struct Q {
    s32 x00;
    s32 x04;
    s32 x08;
    s32 x0C;
};

struct E {
    s32 x00;
    u8 x04;
    struct Q *x08;
};

struct G {
    u8 pad[0x1C];
    struct E *x1C;
    s32 x20;
};
extern struct G gUnk_030001E8;

void *sub_08034854(u32 size);
struct Q *sub_0802BA00(void);

void sub_08030FC8(void)
{
    s32 i;
    gUnk_030001E8.x1C = sub_08034854(0x54);
    for (i = 0; i < 7; i++) {
        struct E *e = &gUnk_030001E8.x1C[i];
        e->x00 = -1;
        e->x08 = sub_0802BA00();
        e->x08->x0C = 0;
        e->x08->x08 = 0;
    }
    gUnk_030001E8.x20 = -1;
}
