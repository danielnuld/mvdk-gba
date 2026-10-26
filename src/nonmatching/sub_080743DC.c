/* NONMATCHING: registers only - '(REG_WAITCNT & ~3)' puts the mask in r0 and the value in r1 (ROM: value r0, mask r1) */
#include "flash.h"

extern u8 (*gUnk_03001F30)(u32);
extern u8 gUnk_03001F2C;

void sub_08073F6C(u8);
void sub_08074014(void);

u32 sub_080743DC(u8 a, u32 b, u8 c)
{
    u32 r = 0;

    sub_08073F6C(a);
    while (1) {
        if (gUnk_03001F30(b) == c)
            break;
        if (gUnk_03001F2C == 0)
            continue;
        if (gUnk_03001F30(b) == c)
            break;
        if (gUnk_03001F3C->ids.separate.makerId == 0xC2)
            FLASH_5555 = 0xF0;
        r = (u16)(a | 0xC000);
        break;
    }
    sub_08074014();
    return r;
}
