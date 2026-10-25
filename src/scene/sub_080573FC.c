#include "player.h"

struct Unk080573FC {
    u8 pad_00[4];
    u8 *x04;
};

extern u16 gUnk_03001BF8;
void sub_080571B0(u32 a, u32 b, u32 c, u32 d, u8 *e);

void sub_080573FC(u32 a, u32 b, u32 c, u32 d, struct Unk080573FC *o)
{
    sub_080571B0(a, b, c, d, o->x04 + gUnk_03001BF8 * 0x34);
}
