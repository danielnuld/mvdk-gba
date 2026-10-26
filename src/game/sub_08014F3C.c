#include "global.h"

#define REG_JOYRE (*(volatile u32 *)0x04000150)
#define REG_JOYCNT (*(volatile u16 *)0x04000140)
#define REG_JOYSTAT (*(volatile u16 *)0x04000158)
#define REG_JOYTR (*(volatile u32 *)0x04000154)

extern u32 gUnk_03000BC8;
extern u8 gUnk_0300006E;
extern u8 gUnk_0300006F;
void sub_080747B8(void);

void sub_08014F3C(void)
{
    u32 recv = REG_JOYRE;
    u32 out = 0;
    u16 flags = REG_JOYCNT;

    REG_JOYSTAT;
    switch (gUnk_03000BC8) {
    case 0:
        if (flags & 2) {
            if (recv == -1) {
                out = recv;
                gUnk_03000BC8 = 1;
            }
        }
        break;
    case 1:
        if (flags & 2) {
            if (recv == -4) {
                out = -1;
            } else if (recv == -1) {
                out = -1;
            }
        }
        break;
    default:
        gUnk_03000BC8 = 0;
        break;
    }
    REG_JOYTR = out;
    if (flags & 1) {
        if (gUnk_0300006F <= 2) {
            gUnk_0300006E++;
            if (gUnk_0300006E > 0x1D) sub_080747B8();
        }
        gUnk_0300006F = 0;
    } else {
        if (gUnk_0300006F > 1) {
            gUnk_0300006F = 2;
            gUnk_0300006E = 0;
        } else {
            gUnk_0300006F++;
        }
    }
    REG_JOYCNT = flags;
}
