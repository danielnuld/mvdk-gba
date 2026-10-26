#include "global.h"

extern u16 gKeysPressed;
extern u16 gKeysHeld;
extern s16 gUnk_030012F8;
extern u32 gUnk_03001A1C;
extern u16 *gUnk_0807DD94;
extern u32 gUnk_030019A0;
extern u8 gUnk_03001744;
extern u32 gUnk_03001938;

void sub_080070E8();
void sub_08071990();
void sub_0806D1AC();
void sub_0800EE70();

void sub_08033024(void)
{
    if (gKeysPressed == 8 || gKeysPressed == 2) {
        sub_080070E8(0xC, 1);
        gUnk_030012F8 = 0;
        gKeysHeld = 0;
        gKeysPressed = 0;
        sub_08071990(0x16, 8, 0x10, 0x40, 0, 0x80, 0);
    } else if (gUnk_03001A1C & 0x2000) {
        u16 *tbl = gUnk_0807DD94;
        if (tbl[0] > gUnk_030012F8) {
            gKeysPressed = tbl[gUnk_030012F8 * 2];
            gKeysHeld = tbl[gUnk_030012F8 * 2 + 1];
            if ((gKeysHeld & 0x200) && (gKeysPressed & 0x40)) {
                sub_080070E8(0x12, 0);
                gUnk_030012F8 = 0;
                gKeysHeld = 0;
                gKeysPressed = 0;
                gUnk_030019A0 |= 0x200000;
                gUnk_03001744 = 1;
            } else {
                sub_0806D1AC(gKeysPressed, gKeysHeld);
                if (gUnk_03001938 & 0x800)
                    sub_0800EE70();
                else
                    gUnk_030012F8++;
            }
        } else {
            sub_080070E8(6, 0);
            gUnk_030012F8 = 0;
            gKeysHeld = 0;
            gKeysPressed = 0;
        }
    }
}
