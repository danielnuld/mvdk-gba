#include "global.h"

struct Unk03000B90 {
    u8 pad[0x10];
    s16 x10;
    s16 x12;
};

extern u8 gUnk_030009FC;
extern u16 gKeysHeld;
extern u16 gKeysPressed;
extern u16 gUnk_03001708;
extern struct Unk03000B90 gUnk_03000B90;

void sub_080331FC(void);
void sub_08004FBC(void);
void sub_08005FA0(void);
void sub_0801B310(void);
s32 sub_08006A34(void);
void sub_080070E8(u32, u32);
void sub_080107E8(s32, s32, u32);
void sub_08008238(void);

void sub_08008CF0(void)
{
    u8 *p = &gUnk_030009FC;
    u16 *h, *k;

    if (*p != 0) {
        sub_080331FC();
    } else {
        sub_080331FC();
        h = &gKeysHeld;
        if (*h == 1) {
            k = &gKeysPressed;
            gUnk_03001708 = 0;
            *h = 0;
            *k = 0;
        } else if (*h != 0) {
            *p = 1;
        }
    }
    sub_08004FBC();
    sub_08005FA0();
    sub_0801B310();
    if ((gKeysPressed & 8) && sub_08006A34() == 7) {
        sub_080070E8(0xd, 1);
        sub_080107E8(gUnk_03000B90.x12, gUnk_03000B90.x10, 0);
    }
    sub_08008238();
}
