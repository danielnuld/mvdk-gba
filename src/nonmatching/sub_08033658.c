/* NONMATCHING: with dy as a register asm("r6") local the dy/address swap is gone; left: the entry loads (ROM: ldr =B8, ldr =B0, ldr [B8], ldr [B0]; ours loads B0 and its value first) and the adds r5 copy before mov ip. Loading a first (a = B8[0]; b = B0[0];) reshuffles everything (n goes to r8).. Round 7: the matched sibling sub_08033704 form (d = B8[0] - B0[0] first) gives the ROM load order but ~90 lines in every declaration order (720 tried); unpinned dy with do/while(0) is worse */
#include "global.h"

extern s32 gUnk_030002B8[2];
extern s32 gUnk_030002B0[2];
extern s32 gUnk_030002C8[2];
extern u16 gUnk_030012A0;
extern u16 gUnk_03001710;

void sub_08033440(void);

s32 sub_08033658(void)
{
    u32 n = 0;
    s32 dx;
    register s32 dy asm("r6");
    s32 a;
    s32 b;
    b = gUnk_030002B0[0];
    a = gUnk_030002B8[0];
    dx = a - b;
    dx = dx < 0 ? b - a : dx;
    dy = gUnk_030002B8[1] - gUnk_030002B0[1];
    if (dy < 0)
        dy = gUnk_030002B0[1] - gUnk_030002B8[1];
    if (b != a) {
        s32 l = gUnk_030002C8[0];
        if (l < 0)
            l = -l;
        if (dx > l && dx > 0xFF) {
            gUnk_030002B0[0] = b + gUnk_030002C8[0];
            goto next;
        }
        gUnk_030002B0[0] = a;
    }
    n = 1;
next:
    {
        s32 b = gUnk_030002B0[1];
        s32 a = gUnk_030002B8[1];
        if (b != a) {
            s32 l = gUnk_030002C8[1];
            if (l < 0)
                l = -l;
            if (dy > l && dy > 0xFF) {
                gUnk_030002B0[1] = b + gUnk_030002C8[1];
                goto done;
            }
            gUnk_030002B0[1] = a;
        }
        n++;
    }
done:
    {
    u16 x = (u32)gUnk_030002B0[0] >> 7;
    u16 y = (u32)gUnk_030002B0[1] >> 7;
    gUnk_030012A0 = x;
    gUnk_03001710 = y;
    }
    sub_08033440();
    {
    u8 r = 0;
    if (n == 2)
        r = 1;
    return r;
    }
}
