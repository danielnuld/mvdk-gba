#include "global.h"

extern u32 gUnk_030009C0;
extern u8 gUnk_03000130;
void sub_0802A8F0(u32 a);
void sub_0802A7A0(u32 a, u32 b, u32 c);
void sub_0802A648(u32 a, u32 b, u32 c);
void sub_0802A5AC(void);

void sub_0802AA9C(u32 a, u32 b, u32 c)
{
    if (gUnk_030009C0 == 0x11 && gUnk_03000130 != 0) {
        if (gUnk_03000130 == 2) {
            sub_0802A8F0(a);
            sub_0802A7A0(a, b, c);
        } else {
            sub_0802A648(a, b, c);
            sub_0802A5AC();
        }
    }
}
