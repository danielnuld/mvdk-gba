#include "gba.h"

extern u8 gUnk_03000C28;
extern s8 gUnk_03000110;
extern s8 gUnk_03000111;
extern u16 gUnk_03000112;
extern u16 gUnk_03000114;

u32 sub_08029C20(void)
{
    if (gUnk_03000C28 != 0) {
        if (gUnk_03000111 != 0) {
            gUnk_03000111--;
            return 1;
        }
        gUnk_03000110--;
        if (gUnk_03000110 > 0) {
            REG_BLDY = gUnk_03000110;
            return 1;
        }
        gUnk_03000C28 = 0;
        gUnk_03000110 = 0;
        REG_BLDCNT = gUnk_03000112;
        REG_BLDALPHA = gUnk_03000114;
        REG_BLDY = 0;
    }
    return 0;
}
