#include "player.h"

/* one of the 5 entries of the effect pool at gUnk_03000330 (0x5C bytes each, allocated by sub_08041ED8) */
struct Effect {
    u8 pad_00[0x58];
    u8 x58;  /* 1 = in use */
    u8 x59;
    u8 pad_5A[0x2];
};

extern struct Effect *gUnk_03000330;
extern u8 gUnk_03000334;  /* number of entries in use */

void sub_08041F2C(u8 i)
{
    if (i <= 4 && gUnk_03000330[i].x58 == 1) {
        gUnk_03000330[i].x58 = 0;
        gUnk_03000330[i].x59 = 0;
        gUnk_03000334--;
    }
}
