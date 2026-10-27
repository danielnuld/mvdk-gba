/* NONMATCHING: the call is sub_080740C0(..., stored = 0x1000) (one variable for the size and the stored checksum: gives the pooled 0xFF7 bound in r2 and stored in r4). Left: the stored RD16 low byte is loaded straight into r4 (ROM: ldrb r1, then adds r4,r1; orrs) and sum/i take r3/r1 (ROM r1/r3)
 * Round 7: after combine the low byte is in its own pseudo; regmove then retargets that load to stored. Tried: declaration orders, a u16/u32 temp, statement expression, hi | lo order, + instead of |, q[0] | q[1] << 8 (38: ldrb [r0, #1] form), a separate checksum variable, do-while(0) on every statement.
 * Round 8: nested do-while(0) on the sum update / sum = 0 / the final compare (no change at all), sum += i + (buf[i] + 1) (36, but different code), split v/sum statements, a do-while loop, for (sum = 0, i = 0; ...), stored as u16/s32, sum u32 with (u16) compare, i u32 with (u16)(i + 1), a u8 lo local, register asm on sum (breaks the u16 zero-extension: 28). */
#include "global.h"

extern u32 gUnk_03000124;
extern u16 gUnk_0300012A;
extern u16 gUnk_03000128;
extern u8 gUnk_02032FF8[];

void sub_080740C0(u16, u32, u32, u32);

#define RD16(a) (*(u8 *)(a) | (*(u8 *)((a) + 1) << 8))

u32 sub_0802A0A8(void)
{
    u8 *p = gUnk_02032FF8;
    u8 *buf;
    u16 sum;
    u16 i;
    u32 stored;
    u32 v;

    if (gUnk_03000124 == 0)
        return 0;
    if (gUnk_0300012A == 0xFFFF)
        return 0;
    sub_080740C0(gUnk_0300012A, 0, 0x02032000, stored = 0x1000);
    if (p[0] == 0x44 && p[1] == 0x4B) {
        if (RD16(0x02032FFA) == stored) {
            stored = RD16(0x02032FFE);
            sum = 0;
            buf = (u8 *)0x02032000;
            for (i = 0; i <= 0xFF7; i++) {
                v = buf[i] + 1;
                sum = sum + (i + v);
            }
            if (stored == sum) {
                u16 t = RD16(0x02032FFC);
                gUnk_03000128 = t;
                return 1;
            }
        }
    }
    return 0;
}
