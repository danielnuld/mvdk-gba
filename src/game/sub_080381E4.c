#include "global.h"

struct S18C0 {
    u8 pad[0x34];
    u32 x34, x38, x3C, x40;
};
extern struct S18C0 gUnk_030018C0;

void CpuSet(const void *src, void *dst, u32 control);
void sub_08037B70(void);
void sub_08037FF4(void);
u32 __udivsi3(u32, u32);

void sub_080381E4(u32 a, u32 b)
{
    u16 z;
    u16 *p;
    sub_08037B70();
    sub_08037FF4();
    p = &z;
    *p = 0;
    CpuSet(&z,&gUnk_030018C0, 0x0100002A);
    gUnk_030018C0.x34 = 0;
    gUnk_030018C0.x38 = a;
    gUnk_030018C0.x3C = b;
    gUnk_030018C0.x40 = b / 12;
}
