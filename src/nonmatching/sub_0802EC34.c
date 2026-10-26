/* NONMATCHING: the 0xFEFF mask is loaded into r3 and copied to r1 before the ands; ROM loads it straight into r1 */
#include "global.h"

struct Sd {
    u8 pad[0x8FC];
};

extern struct Sd *gUnk_030001C4;
extern u8 gUnk_087DED6C[];
extern u8 gUnk_08B2AD88[];
extern s8 gUnk_03000BB4;
extern u8 gUnk_03000B58;

void sub_08034898(u32 a);
void sub_08038B18(void);
u32 sub_08032EB8(void *p);
void sub_08032788(u32 a, u32 b);
void sub_08029C9C(void *p);
void sub_0802EE54(void);
void sub_080348C8(void *a, u32 b, u32 c, u32 d);
void *sub_08034854(u32 size);
void sub_0802DE08(void);
u32 sub_08071FE4(void);
void sub_0807204C(u32 a, u32 b, u32 c);

void sub_0802EC34(void)
{
    sub_08034898(0);
    sub_08038B18();
    *(u16 *)0x04000000 = sub_08032EB8(gUnk_087DED6C) & 0xFEFF;
    sub_08032788(8, 3);
    sub_08029C9C(gUnk_087DED6C);
    if (gUnk_03000BB4 == 0) sub_0802EE54();
    sub_080348C8(gUnk_08B2AD88, 0, 0, 0);
    gUnk_030001C4 = sub_08034854(0x8FC);
    sub_0802DE08();
    if (sub_08071FE4() != 10) sub_0807204C(10, 0x80, 1);
    gUnk_03000BB4 = 1;
    gUnk_03000B58 = 0;
}
