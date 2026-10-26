#include "gba.h"

extern s8 gUnk_03000110;
extern s8 gUnk_03000111;

void sub_08007154(void);

void sub_08029F24(void)
{
    if (gUnk_03000110 <= 0x1E) {
        gUnk_03000110++;
    } else if (gUnk_03000111 != 0) {
        gUnk_03000111--;
    } else {
        gUnk_03000110 = 0x1F;
        *(volatile u16 *)0x04000000 = 0;
        sub_08007154();
    }
    REG_BLDY = gUnk_03000110;
}
