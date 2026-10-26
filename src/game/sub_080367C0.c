#include "global.h"

extern s8 gUnk_03000B80;
extern u8 gUnk_03000B58;
extern u8 gUnk_03000B74;

u32 sub_0800FE2C(u32, u32, u32, u8 *);
u16 sub_0801095C(u8, u8, u8);
void sub_08035A5C(u32, u32, u32, u32, u32);

void sub_080367C0(void)
{
    u8 buf[4];

    if (gUnk_03000B80 == 2) {
        sub_0800FE2C(2, gUnk_03000B58, gUnk_03000B74, buf);
        sub_08035A5C(0xA8, 0x8B, 6, sub_0801095C(gUnk_03000B58, gUnk_03000B74, 2), buf[0] >> 7);
    } else if (gUnk_03000B80 == 3) {
        sub_0800FE2C(3, gUnk_03000B58, gUnk_03000B74, buf);
        sub_08035A5C(0xA8, 0x8B, 6, sub_0801095C(gUnk_03000B58, gUnk_03000B74, 3), buf[0] >> 7);
    }
}
