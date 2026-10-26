#include "global.h"

struct Slot {
    s8 x00;
    u8 x01;
    u8 x02;
    u8 x03;
    u32 x04;
    u8 x08;
    u8 pad09[3];
    u16 x0C;
    u8 pad0E[5];
    u8 x13;
    u8 pad14[0x37C - 0x14];
};
extern struct Slot *gUnk_08078900;
extern u8 *gUnk_080788F4;

extern u8 gUnk_03000B50;
void CpuSet(const void *src, void *dst, u32 control);
void sub_08010DEC(struct Slot *s);
void sub_0802A164(void);

void sub_08014B28(u8 id)
{
    u16 z;
    u16 *p = &z;
    *p = 0;
    CpuSet(p, &gUnk_08078900[id], 0x010001BE);
    sub_08010DEC(&gUnk_08078900[id]);
    if (gUnk_03000B50 == 1) {
        sub_0802A164();
    }
}
