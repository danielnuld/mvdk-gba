#include "player.h"

struct Unk03000330 {
    u8 pad_00[0x58];
    u8 x58;
    u8 x59;
    u8 pad_5A[0x2];
};

extern struct Unk03000330 *gUnk_03000330;
extern u8 gUnk_03000334;

void sub_08041EF0(void)
{
    u8 i;

    for (i = 0; i < 5; i++) {
        gUnk_03000330[i].x58 = 0;
        gUnk_03000330[i].x59 = 0;
    }
    gUnk_03000334 = 0;
}
