#include "global.h"
extern u8 gUnk_03000081;
extern u8 gUnk_03000B80;
extern u8 gUnk_08078D24[];
u8 sub_0800FE2C(u32, u32, u32, u8 *);
void sub_08018418(void *, u32);
void sub_0801A5FC(void)
{
    u8 buf[2];
    u8 i;
    if ((s8)gUnk_03000081 <= 5) {
        i = 0;
        while (i < 8) { if (sub_0800FE2C(0, gUnk_03000081, i, buf)) { sub_08018418(gUnk_08078D24 + i * 0x18, 0xB); i++; continue; } break; }
        if (i > 3) {
            if (i == 7) {
                if (sub_0800FE2C(gUnk_03000B80, gUnk_03000081, 7, buf + 1))
                    sub_08018418(gUnk_08078D24 + i * 0x18, 0xB);
            } else {
                sub_08018418(gUnk_08078D24 + i * 0x18, 0xB);
            }
        }
    }
}
