#include "global.h"

struct Unk03000B90 {
    u8 pad_00[0xC];
    void (*x0C)(void);
    u8 pad_10[2];
    s16 x12;
};

extern u16 gKeysHeld;
extern u32 gUnk_030019A0;
extern u8 gUnk_03001A38;
extern struct Unk03000B90 gUnk_03000B90;

void sub_080331FC(void);
void sub_0800CC6C(void);
void sub_08041F70(void);
u32 sub_0800C5A4(void);
u32 sub_0800EF30(void);
u32 sub_0800EF8C(void);
void sub_08072118(void);
void sub_080070E8(u32 a, u32 b);
void sub_0802BEA4(u32 a);
void sub_0802BE50(void);

void sub_08032210(void)
{
    sub_080331FC();
    if ((gKeysHeld & 0x300) != 0x300) {
        gUnk_030019A0 |= 0x40000000;
    }
    sub_0800CC6C();
    sub_08041F70();
    if (gUnk_03001A38 == 1) {
        gUnk_03001A38 = sub_0800C5A4();
    } else if (gUnk_03001A38 == 2) {
        gUnk_03001A38 = sub_0800EF30();
    } else if (gUnk_03001A38 == 3) {
        gUnk_03001A38 = sub_0800EF8C();
        if (gUnk_03001A38 == 0) {
            sub_08072118();
            sub_080070E8(0x13, 0);
        }
    }
    gUnk_03000B90.x0C();
    if (gUnk_03000B90.x12 == 2) {
        sub_0802BEA4(0);
    } else {
        sub_0802BE50();
    }
}
