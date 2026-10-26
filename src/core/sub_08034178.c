#include "global.h"

extern u16 gKeysHeld;
extern u32 gUnk_030009C0;
extern u8 gUnk_03000B80;
extern u8 gUnk_03000B58;
extern u8 gUnk_03000B74;
extern u8 gUnk_03000BB4;
void sub_080070E8();
void sub_080720AC();
void sub_08071C24();

u32 sub_08034178(void)
{
    if ((gKeysHeld & 0xC) == 0xC && (gKeysHeld & 1) && (gKeysHeld & 2) && gUnk_030009C0 != 7 && gUnk_030009C0 != 0x22) {
        sub_080070E8(7, 1);
        gUnk_03000B80 = 0;
        gUnk_03000B58 = 0;
        gUnk_03000B74 = 0;
        gUnk_03000BB4 = 0;
        sub_080720AC();
        sub_08071C24();
        return 1;
    }
    return 0;
}
