#include "global.h"

#define REG_JOYRE (*(volatile u32 *)0x04000150)
#define REG_JOYCNT (*(volatile u16 *)0x04000140)
#define REG_JOYSTAT (*(volatile u16 *)0x04000158)
#define REG_JOYTR (*(volatile u32 *)0x04000154)

extern u32 gUnk_03000BC8;
extern u32 *gUnk_03000BC0;
extern u32 *gUnk_03000BC4;
extern u32 *gUnk_0807820C;
extern u8 gUnk_0300006C;
extern u8 gUnk_0300006D;
void sub_08006A0C(void);
void sub_080070E8(u32 a, u32 b);
void sub_080747B8(void);

void sub_08014DFC(void)
{
    u32 recv = REG_JOYRE;
    u32 out = 0;
    u16 flags = REG_JOYCNT;

    REG_JOYSTAT;
    switch (gUnk_03000BC8) {
    case 1:
        gUnk_03000BC8 = 2;
    case 2:
        if (flags & 2) {
            if (recv == -4) {
                out = recv;
            } else if (recv == -2) {
                out = recv;
                gUnk_03000BC8 = 3;
                gUnk_03000BC4 = gUnk_03000BC0 = gUnk_0807820C;
            }
        }
        break;
    case 3:
        if (flags & 2) {
            if (recv == -1 || recv == -4 || recv == -2) {
                out = -4;
                gUnk_03000BC8 = 2;
            } else if (recv == -3) {
                out = recv;
                gUnk_03000BC8 = 2;
                sub_08006A0C();
                sub_080070E8(0xB, 0);
            } else {
                *gUnk_03000BC0 = recv;
                out = recv;
                gUnk_03000BC0++;
            }
        }
        break;
    default:
        gUnk_03000BC8 = 2;
        break;
    }
    REG_JOYTR = out;
    if (flags & 1) {
        if (gUnk_0300006D <= 2) {
            gUnk_0300006C++;
            if (gUnk_0300006C > 0x1D) sub_080747B8();
        }
        gUnk_0300006D = 0;
    } else {
        if (gUnk_0300006D > 1) {
            gUnk_0300006D = 2;
            gUnk_0300006C = 0;
        } else {
            gUnk_0300006D++;
        }
    }
    REG_JOYCNT = flags;
}
