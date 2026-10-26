#include "global.h"

void sub_08033D1C();
void sub_0802BCA4();
void sub_0802C1B0();
void sub_0802BF28();

void sub_08032F68(void)
{
    sub_08033D1C();
    sub_0802BCA4(0, 0);
    sub_0802C1B0();
    *(volatile u16 *)0x04000200 = 1;
    sub_0802BF28();
    *(volatile u16 *)0x04000004 = 8;
    *(volatile u16 *)0x04000200 |= 4;
    *(volatile u16 *)0x04000004 |= 0x20;
    *(volatile u16 *)0x04000208 = 1;
}
