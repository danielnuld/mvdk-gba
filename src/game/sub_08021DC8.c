#include "global.h"

void sub_080201EC(u32 a, u32 b, u32 c, u32 d, u32 e);
void sub_0801EEA8(u32 a, u32 b, u32 c, u32 d, u32 e);
void sub_0801CEE4(u32 a, u32 b, u32 c, u32 d, u32 e);
void sub_0801F838(u32 a, u32 b, u32 c, u32 d, u32 e);

void sub_08021DC8(u32 a, u32 b, u32 c, u32 d, u32 e)
{
    sub_080201EC(a, b, c, d, e);
    sub_0801EEA8(a, b, c, d, e);
    sub_0801CEE4(a, b, c, d, e);
    sub_0801F838(a, b, c, d, e);
}
