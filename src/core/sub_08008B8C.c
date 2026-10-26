#include "global.h"

struct Unk03000B90 {
    u32 *p;
    u32 x04;
};

extern u8 gUnk_03001744;
extern u8 gUnk_030009D0;
extern struct Unk03000B90 gUnk_03000B90;
extern u16 gUnk_030009D8;
extern u8 gUnk_03000B60;

void sub_08034898(u32);
void sub_08040D50(void);
void sub_0805727C(void);
void sub_08038B18(void);
void sub_0802B998(void);
void sub_080069BC(void);
void sub_08032C44(void *);
void sub_080041B8(u32);
void sub_08034884(u32);
void sub_0800748C(void);

void sub_08008B8C(void)
{
    gUnk_03001744 = 0;
    sub_08034898(0);
    sub_08040D50();
    sub_0805727C();
    sub_08038B18();
    sub_0802B998();
    sub_080069BC();
    gUnk_030009D0 = gUnk_03000B90.p[3];
    gUnk_030009D8 = 0;
    gUnk_03000B60 = 0;
    sub_08032C44(&gUnk_03000B90);
    sub_080041B8(gUnk_03000B90.x04);
    sub_08034884(2);
    sub_0800748C();
}
