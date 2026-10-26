#include "global.h"

struct Pair {
    u32 x0;
    u32 x4;
};

extern u8 gUnk_030001C8;
extern u8 gUnk_030001C9;
extern u8 gUnk_030001CA;
extern u16 gUnk_03001708;
extern u16 gKeysPressed;
struct Gd {
    u32 cnt;
};
extern struct Gd *gUnk_0807CA94;
extern struct Pair gUnk_0807CA9C[];

void sub_080331FC(void);
void sub_08008238(void);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_080070E8(u32 a, u32 b);
void sub_0802D614(u32 a);

#define PLAY(n) sub_08071990(n, 8, 0x10, 0x40, 0, 0x80, 0)

void sub_0802F1EC(void)
{
    sub_080331FC();
    sub_08008238();
    if (gUnk_030001C8 == 0) {
        if (gUnk_03001708 & 0x40) {
            if (gUnk_030001C9 == 0) return;
            gUnk_030001C9--;
            PLAY(0xb2);
        } else if ((u16)(gUnk_03001708 & 0x80)) {
            if (gUnk_030001C9 != 0) return;
            gUnk_030001C9++;
            PLAY(0xb2);
        } else if (gKeysPressed & 9) {
            PLAY(0x23);
            if (gUnk_030001C9 == 0) {
                if (gUnk_0807CA94->cnt <= 0xb) {
                    PLAY(0x23);
                    sub_080070E8(0x1a, 0);
                } else {
                    PLAY(0x1b);
                }
            } else {
                PLAY(0x23);
                gUnk_030001CA = gUnk_030001C9 = 0;
                gUnk_030001C8 = 1;
            }
        } else if (gKeysPressed & 2) {
            PLAY(0x16);
            sub_080070E8(0x19, 0);
        }
    } else {
        if ((u16)(gUnk_03001708 & 0x40)) {
            if (gUnk_030001C9 == 0) return;
            gUnk_030001C9--;
            if ((u8)gUnk_030001C9 < gUnk_030001CA) gUnk_030001CA = gUnk_030001C9;
            PLAY(0xb2);
        } else if ((u16)(gUnk_03001708 & 0x80)) {
            gUnk_030001C9++;
            if (gUnk_0807CA9C[gUnk_030001C9].x0 == 0) {
                gUnk_030001C9 = gUnk_030001C9 - 1;
            } else {
                PLAY(0xb2);
            }
            if (gUnk_030001C9 >= gUnk_030001CA + 6) gUnk_030001CA = gUnk_030001CA + 1;
        } else if (gKeysPressed & 9) {
            if (gUnk_0807CA94->cnt <= 0xb) {
                PLAY(0x23);
                sub_0802D614(gUnk_0807CA9C[gUnk_030001C9].x4);
            } else {
                PLAY(0x1b);
            }
        } else if (gKeysPressed & 2) {
            PLAY(0x16);
            gUnk_030001C8 = 0;
            gUnk_030001C9 = 1;
        }
    }
}
