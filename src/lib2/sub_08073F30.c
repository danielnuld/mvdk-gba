#include "flash.h"

extern u8 gUnk_03000880;
extern vu16 *gUnk_03000884;
void sub_08073F08(void);

u16 sub_08073F30(u8 n, void (**fn)(void))
{
    if (n > 3)
        return 1;
    gUnk_03000880 = n;
    gUnk_03000884 = (vu16 *)(0x04000100 + gUnk_03000880 * 4);
    *fn = sub_08073F08;
    return 0;
}
