#include "global.h"

void sub_080331FC(void);
s8 sub_0801BAD8(void);
void sub_0800F070(u8);
void sub_0800CC6C(void);

void sub_0801BE7C(void)
{
    sub_080331FC();
    switch (sub_0801BAD8()) {
    case 0:
        sub_0800F070(0);
        break;
    case 1:
        sub_0800F070(1);
        break;
    case 2:
        sub_0800F070(2);
        break;
    }
    sub_0800CC6C();
}
