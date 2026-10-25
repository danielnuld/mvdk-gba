#include "gba.h"

extern u8 gUnk_03000C28;   /* a fade is running */
extern s8 gUnk_03000110;   /* its brightness (BLDY), down by 4 a frame */
extern u16 gUnk_03000112;  /* BLDCNT and BLDALPHA to restore at its end */
extern u16 gUnk_03000114;

/* one step of the fade: 1 while it runs; at its end the blending registers back, 0 */
u32 sub_08029EB4(void)
{
    if (gUnk_03000C28 != 0) {
        if (gUnk_03000110 <= 0) {
            gUnk_03000C28 = 0;
            gUnk_03000110 = 0;
            REG_BLDCNT = gUnk_03000112;
            REG_BLDALPHA = gUnk_03000114;
            REG_BLDY = 0;
        } else {
            gUnk_03000110 -= 4;
            if (gUnk_03000110 < 0)
                gUnk_03000110 = 0;
            REG_BLDY = gUnk_03000110;
            return 1;
        }
    }
    return 0;
}
