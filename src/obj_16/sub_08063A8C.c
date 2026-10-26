#include "player.h"

struct Boss {
    u8 pad_00[4];
    u32 x04;
    u8 pad_08[4];
    u32 x0C;
    u8 pad_10[0xC];
    u16 x1C;
    u8 pad_1E[0x12];
    u8 x30;
    u8 x31;
    u8 x32;
    u8 pad_33;
    u16 x34;
    u8 x36;
    u8 x37;
    u8 x38;
    u8 x39;
    u8 x3A;
    u8 pad_3B;
    u16 x3C;
};

extern struct Boss *gUnk_030006E0;
extern u8 gUnk_03001D54;
extern u8 gUnk_08664120[];

void *sub_08034854(u32 size);
void sub_08034238(void);
void sub_0803425C(u32 a, u32 b, u32 c);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

void sub_08063A8C(void)
{
    gUnk_030006E0 = sub_08034854(0x1FC);
    gUnk_030006E0->x39 = 0;
    gUnk_030006E0->x30 = 1;
    gUnk_030006E0->x0C = 0;
    gUnk_030006E0->x31 = 1;
    gUnk_030006E0->x32 = 0;
    gUnk_030006E0->x34 = 0xF0;
    gUnk_030006E0->x04 = (u32)gUnk_08664120;
    gUnk_030006E0->x36 = 0;
    gUnk_030006E0->x37 = 3;
    gUnk_030006E0->x38 = 3;
    gUnk_03001D54 = 0;
    gUnk_030006E0->x3C = 0x10;
    gUnk_030006E0->x3A = 0;
    gUnk_030006E0->x1C = 0xF0;
    sub_08071990(0x4B, 8, 0x10, 0x40, 0, 0x80, 0);
    sub_08034238();
    sub_0803425C(0, 0, 1);
}
