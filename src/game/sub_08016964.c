#include "global.h"

extern u16 gKeysPressed;
extern u8 gUnk_03000082;
extern u8 gUnk_03000B80;
extern u8 gUnk_03000B58;
extern u8 gUnk_03000B74;
struct S4 { u32 x0; u32 x4; };
extern struct S4 *gUnk_03000B90;

s32 sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_0800F6EC(s32 a, u32 b);
void sub_08004428(u32 a);
void sub_080070E8(u32 a, u32 b);

void sub_08016964(void)
{
    u32 r4 = gKeysPressed & 0x40;
    u32 r2;

    if (r4) {
        gUnk_03000082 = 1;
        sub_08071990(0xB2, 8, 0x10, 0x40, 0, 0x80, 0);
    } else if ((r2 = gKeysPressed & 9) != 0) {
        gUnk_03000B80 = 4;
        sub_08071990(0x23, 8, 0x10, 0x40, r4, 0x80, r4);
        sub_0800F6EC(0, 0);
        gUnk_03000B58 = r4; gUnk_03000B74 = r4;
        sub_08004428(gUnk_03000B90->x4);
        sub_080070E8(0xD, 1);
    } else if (gKeysPressed & 2) {
        sub_08071990(0x16, 8, 0x10, 0x40, r2, 0x80, r2);
        sub_080070E8(3, 1);
    }
}
