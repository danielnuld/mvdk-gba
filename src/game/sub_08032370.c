#include "global.h"

extern u8 gUnk_03001A38;
extern u32 gUnk_030019A0;
extern u8 gUnk_03000B78;
extern u8 gUnk_03001A00;

void sub_080720E4(void);
void sub_08040F54(void);
void sub_08071C24(void);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

void sub_08032370(void)
{
    sub_080720E4();
    sub_08040F54();
    gUnk_03001A38 = 1;
    sub_08071C24();
    sub_08071990(0x1A, 8, 0x10, 0x40, 0, 0x80, 0);
    gUnk_030019A0 &= 0xBFFFFFFF;
    gUnk_03000B78 = 1;
    gUnk_03001A00 = 0;
}
