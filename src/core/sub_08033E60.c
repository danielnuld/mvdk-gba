#include "global.h"

extern void (*gUnk_030012C0)(void);
void sub_08033EBC();
void sub_08034138();
void sub_0800012C();

void sub_08033E60(void)
{
    volatile u32 *d;
    sub_08033EBC();
    gUnk_030012C0 = sub_08034138;
    d = (volatile u32 *)0x040000D4;
    d[0] = (u32)sub_0800012C;
    d[1] = 0x03001300;
    d[2] = 0x80000200;
    d[2];
    *(u32 *)0x03007FFC = 0x03001300;
}
