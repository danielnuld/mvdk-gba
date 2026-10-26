#include "player.h"

struct Slot {
    u8 pad_00[8];
    u8 x08;
    u8 pad_09[0x313 - 9];
    u8 x313;
    u8 pad_314[0x37C - 0x314];
};

extern u8 gUnk_03000058;
extern u8 gUnk_03000059;
extern u8 gUnk_0300005B;
extern u8 gUnk_03000B80;
extern u8 gUnk_03000B58;
extern u8 gUnk_03000B74;
extern struct Slot *gUnk_08078900;
extern u8 gUnk_080A8668;
extern u8 *gUnk_080788F4;

void sub_08071990(u32, u32, u32, u32, u32, u32, u32);
void sub_080070E8(u32, u32);
s8 sub_08034004(void);

static inline u8 chk(u8 i)
{
    struct Slot *s = &gUnk_08078900[i];

    if (i != 3 && (s->x313 & 0x80) && s->x08 >= gUnk_080A8668)
        return 1;
    return 0;
}

void sub_08011CB4(void)
{
    u16 a = gKeysPressed & 0x40;
    u16 b;

    if (a) {
        a = 0;
        sub_08071990(0xB2, 8, 0x10, 0x40, a, 0x80, a);
        gUnk_03000059 = gUnk_03000058;
        gUnk_03000058 -= 6;
        gUnk_0300005B = a;
    } else {
        b = gKeysPressed & 0x20;
        if (b) {
            if (gUnk_03000058 > 6) {
                a = chk(gUnk_03000058 - 7);
                if (a) {
                    sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
                    gUnk_03000059 = gUnk_03000058;
                    gUnk_03000058--;
                    goto join;
                } else {
                    sub_08071990(0x17, 8, 0x10, 0x40, a, 0x80, a);
                    gUnk_03000059 = gUnk_03000058;
                    gUnk_03000058 = a;
                }
            } else {
                sub_08071990(0x17, 8, 0x10, 0x40, a, 0x80, a);
                gUnk_03000059 = gUnk_03000058;
                gUnk_03000058 = a;
            }
            gUnk_0300005B = a;
        } else if (gKeysPressed & 0x10) {
            if (gUnk_03000058 <= 7) {
                a = chk(gUnk_03000058 - 5);
                if (a) {
                    sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
                    gUnk_03000059 = gUnk_03000058;
                    gUnk_03000058++;
                } else {
                    sub_08071990(0x17, 8, 0x10, 0x40, a, 0x80, a);
                    gUnk_03000059 = gUnk_03000058;
                    gUnk_03000058 = 5;
                    gUnk_0300005B = a;
                }
            } else {
                sub_08071990(0x17, 8, 0x10, 0x40, b, 0x80, b);
                gUnk_03000059 = gUnk_03000058;
                gUnk_03000058 = 5;
                gUnk_0300005B = b;
            }
        }
    }
join:
    if (gKeysPressed & 0x80)
        sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
    if (sub_08034004()) {
        sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
        gUnk_03000B80 = 2;
        if (gUnk_03000058 == 3) {
            sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
            sub_080070E8(0x1D, 1);
        } else {
            *gUnk_080788F4 = gUnk_03000058 - 6;
            gUnk_03000B58 = 0;
            gUnk_03000B74 = 0;
            sub_080070E8(9, 1);
        }
    }
}
