#include "global.h"

struct Unk03000B90 {
    u32 *p;
    u32 x04;
};

extern u8 gUnk_03000B60;
extern struct Unk03000B90 gUnk_03000B90;


void sub_08071BE0(void);
void sub_08034898(u32);
void sub_08040D50(void);
void sub_0805727C(void);
void sub_08032C44(void *);
void sub_080041B8(u32);
void sub_08038B18(void);
void sub_08071C00(void);
void sub_08033F80(u32, u32);
void sub_08004428(u32);
void sub_08034884(u32);
void sub_08008C9C(void);

void sub_08008C34(void)
{
    sub_08071BE0();
    gUnk_03000B60 = 0;
    sub_08034898(0);
    sub_08040D50();
    sub_0805727C();
    sub_08032C44(&gUnk_03000B90);
    sub_080041B8(gUnk_03000B90.x04);
    sub_08038B18();
    sub_08071C00();
    *(volatile u16 *)0x04000000 &= 0xFF7F;
    sub_08033F80(0, 0);
    sub_08004428(gUnk_03000B90.p[1]);
    sub_08034884(2);
    sub_08008C9C();
}
