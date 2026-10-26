#include "global.h"

extern s8 gUnk_03000BB4;
extern s8 gUnk_03000B58;
extern s8 gUnk_03000B74;
extern u32 *gUnk_0807CA98;
extern u32 *gUnk_03000B90;

void sub_0800F6EC(s32, s32);
void sub_0802EDAC(s32);
void sub_08004428(u32);
void sub_080070E8(u32, u32);

void sub_08008A9C(void)
{
    if (gUnk_03000BB4 == 0) {
        sub_0800F6EC(gUnk_03000B58, gUnk_03000B74);
    } else {
        u32 *t = gUnk_0807CA98;
        u32 *e = t + gUnk_03000B74;
        if (*e != 0) {
            sub_0802EDAC(gUnk_03000B74);
        } else {
            sub_080070E8(0x18, 0);
            return;
        }
    }
    sub_08004428(gUnk_03000B90[1]);
    sub_080070E8(0xd, 0);
}
