#include "global.h"

extern u8 gUnk_030012D0[];
extern void (*gUnk_030012C0)(void);
extern volatile u16 gUnk_03001700;
extern u16 gUnk_03001748;
extern u32 gUnk_03001730[];

void sub_0802BEEC();
void sub_0802BFA4();
void sub_0802C144();
void sub_0802C058();
void sub_0807194C();
void sub_08076350();
void sub_08033EC8();
void CpuSet();
void sub_0802BE74();
void sub_08071800();
void sub_08076358();

void sub_08033DCC(void)
{
    u16 v;
    sub_0802BEEC(gUnk_030012D0);
    sub_0802BFA4();
    sub_0802C144(*(u16 *)(gUnk_030012D0 + 6));
    sub_0802C058();
    sub_0807194C();
    sub_08076350();
    if (gUnk_030012C0 != 0) {
        v = gUnk_03001700;
        if (v == 0) {
            sub_08033EC8();
            gUnk_03001748 = v;
            CpuSet(gUnk_03001730, gUnk_030012D0, 8);
            sub_0802BEEC(gUnk_030012D0);
            sub_0802BE74();
            gUnk_030012C0();
            sub_08033EC8();
        }
    } else {
        sub_08033EC8();
        sub_08033EC8();
    }
    gUnk_03001748++;
    sub_08071800();
    sub_08076358();
}
