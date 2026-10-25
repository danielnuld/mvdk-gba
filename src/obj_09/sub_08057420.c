#include "player.h"

struct Unk08057420 {
    u8 pad_00[4];
    void *x04;
};

extern u16 gUnk_03001BF8;
void sub_08056FD8(void *p);
void sub_080351C4(u32 a, u32 b, u32 c);

void sub_08057420(struct Unk08057420 *o)
{
    gUnk_03001BF8 = 0;
    sub_08056FD8(o->x04);
    sub_080351C4(0, 0, 0);
}
