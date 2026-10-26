#include "global.h"

extern s8 gUnk_03000B80;
extern s32 gUnk_030009C0;
extern u32 gUnk_0807DD34[];
extern u32 gUnk_0807DD4C[];
extern u32 gUnk_0807DD64[];
extern u32 gUnk_0807DD7C[];

void sub_08032788(u32 a, u32 b);

void sub_08032B30(u16 a, u16 b)
{
    if (gUnk_03000B80 == 0) {
        if (gUnk_030009C0 == 5) {
            if ((s16)a <= 5) {
                sub_08032788(gUnk_0807DD34[(s16)b], 1);
            } else {
                sub_08032788(gUnk_0807DD4C[(s16)b], 1);
            }
        } else if ((s16)a <= 0xB) {
            sub_08032788(gUnk_0807DD34[(s16)b], 1);
        } else if ((s16)a == 0xC) {
            sub_08032788(gUnk_0807DD4C[(s16)b], 1);
        } else if ((s16)a == 0xD) {
            sub_08032788(gUnk_0807DD64[(s16)b], 1);
        }
    } else if (gUnk_03000B80 == 1) {
        if ((s16)a <= 5) {
            sub_08032788(gUnk_0807DD7C[(s16)b], 1);
        } else if ((s16)b == 2) {
            sub_08032788(0x3A, 1);
        } else {
            sub_08032788(gUnk_0807DD64[(s16)b], 1);
        }
    } else if (gUnk_03000B80 == 2) {
        sub_08032788(gUnk_0807DD34[(s16)b], 1);
    } else if (gUnk_03000B80 == 3) {
        sub_08032788(gUnk_0807DD7C[(s16)b], 1);
    } else if (gUnk_03000B80 == 4) {
        sub_08032788(0x3E, 1);
    } else if (gUnk_03000B80 == 5) {
        sub_08032788(0x3F, 1);
    }
}
