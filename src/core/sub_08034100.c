#include "global.h"

extern void (*gUnk_030012FC)(void);
void sub_08033F28();

void sub_08034100(void)
{
    if (gUnk_030012FC != 0)
        gUnk_030012FC();
    sub_08033F28();
}
