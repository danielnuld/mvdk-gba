#include "global.h"

void sub_080240D0(u32, u32, u32, u32, u32);
void sub_0802200C(u32, u32, u32, u32, u32);
void sub_08023C08(u32, u32, u32, u32, u32);

void sub_08027EC8(u32 a, u32 b, u32 c, u32 d, u32 e)
{
    sub_080240D0(a, b, c, d, e);
    sub_0802200C(a, b, c, d, e);
    sub_08023C08(a, b, c, d, e);
}
