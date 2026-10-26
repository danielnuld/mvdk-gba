#include "global.h"

extern void (*gUnk_030012A8)(void);
void sub_08033F6C();

void sub_0803411C(void)
{
    if (gUnk_030012A8 != 0)
        gUnk_030012A8();
    sub_08033F6C();
}
