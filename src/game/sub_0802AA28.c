#include "player.h"

extern u8 gUnk_03000130;
void sub_080331FC(void);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_080070E8(u32 a, u32 b);
void sub_08072118(void);

void sub_0802AA28(void)
{
    sub_080331FC();
    if (gUnk_03000130 == 2) {
        if (gKeysPressed & 0xA)
            gUnk_03000130 = 3;
    } else if (gUnk_03000130 == 0) {
        *(volatile u16 *)0x04000000 &= 0x7FFF;
        sub_08071990(0x16, 8, 0x10, 0x40, 0, 0x80, 0);
        sub_080070E8(0x13, 0);
        sub_08072118();
    }
}
