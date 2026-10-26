#include "global.h"

extern u16 gKeysPressed;
extern s8 gUnk_03000081;
extern u8 gUnk_03000082;
extern u8 gUnk_03000083;

s32 sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_080070E8(u32 a, u32 b);

void sub_08016A24(void)
{
    u32 a = gKeysPressed & 0x80;
    u16 b;
    u16 c;
    u8 v;

    if (a) {
        gUnk_03000082 = 5;
        v = 0xE; gUnk_03000083 = v;
        *(volatile u16 *)0x04000000 = 0x1F40;
        sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
    } else {
        if ((b = gKeysPressed & 0x10)) {
            sub_08071990(0x1B, 8, 0x10, 0x40, a, 0x80, a);
        } else if (gKeysPressed & 0x20) {
            gUnk_03000081--;
            gUnk_03000082 = 3;
            sub_08071990(0x17, 8, 0x10, 0x40, b, 0x80, b);
        }
        if ((c = gKeysPressed & 9)) {
            gUnk_03000082 = 5;
            v = 0xE; gUnk_03000083 = v;
            *(volatile u16 *)0x04000000 = 0x1F40;
            sub_08071990(0x18, 8, 0x10, 0x40, 0, 0x80, 0);
        } else if (gKeysPressed & 2) {
            sub_08071990(0x16, 8, 0x10, 0x40, c, 0x80, c);
            sub_080070E8(3, 1);
        }
    }
}
