#include "global.h"

struct Sd {
    u8 pad[0xC8];
    u16 xC8;
};
struct Reg {
    u8 pad[0xC];
    u16 xC;
};

extern struct Sd *gUnk_030001C4;
extern struct Reg gUnk_03001730;
void sub_0801B310(void);

void sub_0802ECC8(void)
{
    gUnk_030001C4->xC8 += 0x50;
    gUnk_03001730.xC = gUnk_030001C4->xC8 >> 8;
    sub_0801B310();
}
