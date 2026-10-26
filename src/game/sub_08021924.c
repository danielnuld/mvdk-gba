#include "global.h"

struct Ctx {
    u8 x00;
    u8 state;
    u8 pad02[0x12];
    u16 timer;
    u8 x16;
    u8 x17;
};

extern u8 gUnk_03000BBC;
extern struct Ctx *gUnk_030000D4;
extern void (*gUnk_030000DC)(void);

void sub_08029C20(void);
void sub_0800881C(void);
void sub_080331FC(void);
void CpuSet(const void *src, void *dst, u32 control);

void sub_08021924(void)
{
    u32 raw = gUnk_03000BBC;
    s32 q;
    s32 id;
    u16 zero;
    u16 *z;
    sub_08029C20();
    sub_0800881C();
    z = &zero;
    *z = 0;
    CpuSet(z, &gUnk_030000D4->x16, 0x01000001);
    gUnk_030000D4->x17 = q = ((id = (s8)raw) * 0x199A) >> 16;
    gUnk_030000D4->x16 = id - gUnk_030000D4->x17 * 10;
    if (gUnk_030000D4->x16 > 9)
        gUnk_030000D4->x16 = 9;
    gUnk_030000D4->x17 = q;
    gUnk_030000D4->timer++;
    gUnk_030000DC();
    sub_080331FC();
}
