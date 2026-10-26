#include "gba.h"

extern s8 gUnk_03000110;
extern s8 gUnk_03000111;

u32 sub_08029F7C(void)
{
    if (gUnk_03000110 <= 0x1E) {
        gUnk_03000110++;
    } else {
        if (gUnk_03000111 == 0) {
            gUnk_03000110 = 0x1F;
            return 1;
        }
        gUnk_03000111--;
    }
    REG_BLDY = gUnk_03000110;
    return 0;
}
