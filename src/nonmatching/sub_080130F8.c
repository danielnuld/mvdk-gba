/* NONMATCHING: ROM keeps the digit count in a separate counter spilled to [sp,#8] (str after the hoisted loads, ldr/subs/str at the loop end), px in r8 set after the hoisted loads too, v in sb, OAM base r6. A separate `s32 i = n` counter gives the spill but swaps px/v (r8/sb) and the OAM base reg; this `s16 i` is the closest by line count (24) but sign-extends the decrement */
#include "player.h"

extern u16 gUnk_03000040;
extern u16 gUnk_0300192C;
extern u16 gUnk_03001930;
extern struct OamData gUnk_03000EA0[];
extern const u8 gUnk_08617F24[];
extern const u8 gUnk_08617F1C[];

u32 __umodsi3(u32, u32);
u32 __udivsi3(u32, u32);

void sub_080130F8(u8 x, u8 y, u8 n, u16 v, u8 pal)
{
    s32 px;
    s16 i;


    px = x + (n - 1) * 8;
    for (i = n; i != 0; i--) {
        u16 d = v % 10;

        {
            volatile u32 *dma = (volatile u32 *)0x040000D4;
            dma[0] = (u32)gUnk_08617F24 + (d << 5);
            dma[1] = 0x06010000 + gUnk_0300192C;
            dma[2] = 0x84000008;
            dma[2];
        }
        {
            volatile u32 *dma = (volatile u32 *)0x040000D4;
            dma[0] = (u32)gUnk_08617F1C;
            dma[1] = (u32)&gUnk_03000EA0[gUnk_03000040];
            dma[2] = 0x84000002;
            dma[2];
        }
        gUnk_03000EA0[gUnk_03000040].tileNum += gUnk_03001930;
        gUnk_03000EA0[gUnk_03000040].x = px;
        gUnk_03000EA0[gUnk_03000040].y = y;
        gUnk_03000EA0[gUnk_03000040].paletteNum += pal;
        gUnk_03000EA0[gUnk_03000040].priority = 2;
        gUnk_03001930++;
        gUnk_0300192C += 0x20;
        gUnk_03000040++;
        v = v / 10;
        px -= 5;
    }
}
