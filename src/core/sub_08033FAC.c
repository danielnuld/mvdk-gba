#include "global.h"

extern u16 gUnk_030012A0;
extern u16 gUnk_03001710;
void sub_08033440();

void sub_08033FAC(u16 a, u16 b)
{
    gUnk_030012A0 = a;
    gUnk_03001710 = b;
    sub_08033440();
}
