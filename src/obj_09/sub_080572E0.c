#include "player.h"

struct Unk080572E0 {
    u8 pad_00[8];
    u32 x08;
    u32 x0C;
};

extern u32 gUnk_03001BE8;
extern u8 gUnk_03001C34;
void sub_08056494(struct Unk080572E0 *o);
s32 sub_08033658(void);

void sub_080572E0(struct Unk080572E0 *o)
{
    if (gUnk_03001BE8 == o->x08) {
        sub_08056494(o);
    } else if (gUnk_03001BE8 > o->x08 || gUnk_03001BE8 < o->x0C) {
        if (gUnk_03001C34 != 0 && sub_08033658() != 0)
            gUnk_03001C34 = 0;
    }
}
