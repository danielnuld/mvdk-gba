#include "global.h"

struct G {
    u8 pad0[0x1132];
    s16 x1132;
    u8 pad1134[0x10];
    s16 *x1144;
};

extern struct G *gUnk_030000FC;

void sub_08071C24(void);
void sub_08071990(s32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

void sub_080290E0(void)
{
    sub_08071C24();
    sub_08071990(gUnk_030000FC->x1144[gUnk_030000FC->x1132], 8, 0x10, 0x40, 0, 0x80, 0);
}
