#include "global.h"

extern u8 gUnk_03000130;
extern u8 gUnk_03000131;
extern u8 gUnk_03000132;
extern u8 gUnk_03000133;
extern u32 gUnk_03001938;

void sub_08032788(u32, u32);

void sub_0802A4B4(void)
{
    u32 k;

    *(volatile u16 *)0x04000000 |= 0x8000;
    gUnk_03000130 = 1;
    gUnk_03000131 = 4;
    gUnk_03000132 = 2;
    sub_08032788(5, 2);
    k = gUnk_03001938;
    if (k & 2) {
        gUnk_03000133 = 0;
    } else if (k & 4) {
        gUnk_03000133 = 1;
    } else if (k & 8) {
        gUnk_03000133 = 2;
    } else if (k & 0x10) {
        gUnk_03000133 = 3;
    } else if (k & 0x20) {
        gUnk_03000133 = 4;
    } else if (k & 0x40) {
        gUnk_03000133 = 5;
    } else if (k & 0x80) {
        gUnk_03000133 = 6;
    } else if (k & 0x1000) {
        gUnk_03000133 = 7;
    } else if (k & 0x4000) {
        gUnk_03000133 = 8;
    }
}
