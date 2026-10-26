#include "global.h"

extern u16 gUnk_03000A0C;
extern volatile u16 gUnk_0400000A;

void sub_08034898(u32);
void sub_08008CE4(void);
void sub_080069E8(void);
void sub_080040D8(void);
void sub_0802C20C(void);
void sub_080386DC(void);
void sub_08004634(u32);
void sub_0800EF0C(void);

void sub_08008C9C(void)
{
    sub_08034898(2);
    sub_08008CE4();
    sub_080069E8();
    sub_080040D8();
    sub_0802C20C();
    sub_080386DC();
    sub_08004634(0);
    gUnk_03000A0C = gUnk_0400000A;
    gUnk_0400000A &= 0xFFFC;
    sub_0800EF0C();
}
