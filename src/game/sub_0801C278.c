#include "global.h"

extern u8 gUnk_030000C6;
extern u8 gUnk_030000C4;
extern u8 gUnk_030000C1;
extern u8 gUnk_030000C5;
extern u8 gUnk_030000C7;
extern u8 gUnk_030000C8;
extern u16 gUnk_030009D8;
extern u16 gKeysPressed;
extern s8 gUnk_03000BB4;
extern u8 gUnk_03000B58;
extern u8 gUnk_03000B74;
extern u8 gUnk_03000B80;
extern s16 gUnk_0807976C[];
extern struct { u8 pad[0x12]; s16 x12; } gUnk_03000B90;

void sub_08029C20(void);
void sub_080331FC(void);
void sub_08071990(s32, s32, s32, s32, s32, s32, s32);
void sub_080720AC(void);
void sub_080070E8(s32, s32);
void sub_08071E14(s32);
void sub_08008238(void);

void sub_0801C278(void)
{
    sub_08029C20();
    sub_080331FC();
    gUnk_030000C6++;
    if (gUnk_030000C4 != 0) {
        if (gUnk_030009D8 <= 0x270F)
            gUnk_030009D8++;
        if (gKeysPressed & 0x30) {
            gUnk_030000C1 ^= 1;
            sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
        }
        if (gUnk_030009D8 == 0x78)
            *(volatile u16 *)0x04000000 |= 0x400;
        if ((gKeysPressed & 9) && gUnk_030009D8 > 0x78) {
            sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
            if (gUnk_030000C1 == 0) {
                sub_080720AC();
                if (gUnk_03000BB4 != 0)
                    sub_080070E8(0x18, 1);
                else if (gUnk_030000C5 != 0)
                    sub_080070E8(8, 1);
                else
                    sub_080070E8(0xD, 1);
            } else {
                sub_080720AC();
                gUnk_03000B58 = 0;
                gUnk_03000B74 = 0;
                gUnk_03000B80 = 0;
                sub_080070E8(7, 1);
            }
        } else if (gUnk_030009D8 > 0x270F) {
            sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
            sub_080720AC();
            gUnk_03000B58 = 0;
            gUnk_03000B74 = 0;
            gUnk_03000B80 = 0;
            sub_080070E8(7, 1);
        }
    } else {
        if (gUnk_030009D8 <= 1000)
            gUnk_030009D8++;
        if ((gKeysPressed & 9) && gUnk_030000C7 != 0 && gUnk_030000C8 == 0x28) {
            sub_080720AC();
            sub_08071E14(gUnk_0807976C[gUnk_03000B90.x12]);
            sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
            sub_080070E8(0x15, 1);
        }
    }
    sub_08008238();
}
