#include "global.h"

struct G {
    u8 pad0[0x1134];
    s16 x1134;
};

extern struct G *gUnk_030000FC;
extern u16 gUnk_03000100;
extern const u8 gUnk_08079990[];
extern const u8 gUnk_08079988[];

void sub_0802D468(u32 a, u32 b, u32 c, u32 d);
void sub_080070E8(u32 a, u32 b);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

void sub_08029128(void)
{
    sub_0802D468(3, gUnk_08079990[gUnk_030000FC->x1134], 4, gUnk_08079988[gUnk_030000FC->x1134]);
    sub_080070E8(0x1E, 1);
    gUnk_03000100 = gUnk_030000FC->x1134;
    sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
}
