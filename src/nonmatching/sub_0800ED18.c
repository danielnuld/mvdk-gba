/* NONMATCHING: dataflow and order follow the ROM (src evaluated before the DMA base); left: register allocation:
 * the ROM gives b1/a1 r6/r7, the base ip, keeps 0x84000080 in sb and rematerializes 0x06010000 and 0x200 per use;
 * ours gives the base r7, 0x06010000 ip and 0x200 sb.
 * Round 10: integer 0x06010000, a u32 ctrl local, do-while(0) (1-5 levels) around dma[2] = ctrl and/or the b1/a1
 * updates: no gain (best 142 raw but worse normalised: ctrl then loaded at entry, not at its first use as in the ROM).
 * Round 12: ctrl as `u32 ctrl = 0x84000080; asm("" : "+r"(ctrl));` makes it one non-constant pseudo like the ROM's sb
 * (a literal or plain local is rematerialised from the pool) but the zero then loses its register (152-156); greedy
 * asm/label insertion on top: no gain. Unchanged.
 * Round 13: not retried.
 * Round 14 (150 -> 126, normalised 54 -> 44): the whole function is one block, so local-alloc decides (qty priority =
 * floor_log2(refs)*refs/(death-birth)); pseudos preferring STACK_REG (base, used only as reg+const*4) go to global.
 * ctrl set at its first use plus one asm use (ctrl now sb), 0x200 as a local k with an asm use at the end (life longer:
 * loses its register, rematerialised as in the ROM), a1 = *a + 0x10 then asm(+r a1) (a1 prefers STACK_REG -> global,
 * b1 now r6, zero r8). Left: 0x06010000 still gets sl locally (ROM: none), b2 r5 (ROM sl), base r7 / a1 ip swapped
 * (ROM base ip, a1 r7); 0x06010000 asm uses at the end only raise its priority.
 * Round 15 (126 -> 120, normalised 44 -> 28): dropped the 0x200 asm-use at the end in favour of one after the call,
 * asm uses of ctrl before/after the call and of b1 after its last use, 16 asm("") fillers after the call (ctrl's
 * local priority below the zero's): base ip, zero r8, ctrl sb, b1 r6, a1 r7, a2 r3, dma r4 now as in the ROM. Left:
 * 0x06010000 still takes sl, so b2 (local r5, kicked out by reload) has no register to retry into and is spilled
 * (ROM sl). The ROM's per-use 06010000 loads into r3/r5 look like reload of a register-less constant. Per-use
 * `({ p = gUnk_06010000; asm volatile("" : "+r"(p)); p; })` with `(u32)*b + p` gives the right load shape but those
 * temps then outrank a2/b1 (166-206, normalised 22 with greedy asm uses); b2 asm "+r" (global): 138.
 * Round 16 (120 -> 36, normalised 28 -> 16): the call is sub_0806CFB0(a, (u32)b) (its real prototype: a/b stay
 * live in r0/r1, so the tail temps use r2/r3 as in the ROM; the ctrl asm uses and fillers became unnecessary), and
 * 0x06010000 is a function-scope `u8 *v6` with one asm("" :: "g"(v6)) at the end (global, no register: reloaded per
 * use through r3/r5 as in the ROM). Left: k (0x200) takes sl and b2, kicked out of r5 by reload, is spilled (ROM: k
 * no register, b2 sl). Theory: the ROM's k was local in r5 above b2 in priority, kicked out by the r5 spill with no
 * retry register, while b2 got sl. Tried: fillers around b2, do-while(0) levels on the 0x200 adds (46-172), an "=h"
 * dummy (136), no k (46), k with "r" use (36).
 * Round 17 (36 -> 28, normalised 16): asm("" :: "r"(b2)) after *b = b2. Dumps: everything is local-alloc
 * (one block); k is local (5 refs/152 insns, lowest priority) and gets sl, b2 local r5 is kicked by the r5 spill
 * and its retry finds no register. Tried: many "g"(k) uses (k then takes a low reg, b1/b2 shuffle: 54-168), +b1 refs,
 * b2 set twice (no change), b2 global via an address-taken label after the call (b2 crosses the call: MEM, 150)
 * or mid-function (everything turns global, 268-286), greedy g(k)/b1/b2/a1/filler insertion (28 local min).
 * ROM order needs zero r8, ctrl sb before b2 in local alloc (b2 then sl) with k no register.
 */
#include "global.h"

#define DMA3_SET(src, dst, ctrl)                        \
    {                                                   \
        u32 s_ = (u32)(src);                            \
        volatile u32 *dma = (volatile u32 *)0x040000D4; \
        dma[0] = s_;                                    \
        dma[1] = (u32)(dst);                            \
        dma[2] = (ctrl);                                \
        dma[2];                                         \
    }

struct S {
    u8 pad00[0x14];
    u32 x14;
    u8 pad18[4];
    u32 x1C;
    u8 pad20[8];
    u32 x28;
    u32 x2C;
    u8 pad30[1];
    u8 x31;
    u8 x32;
    u8 x33;
    u8 pad34[4];
    u8 x38;
    u8 x39;
    u8 pad3A[0xA];
    u32 x44_;
};

extern u8 gUnk_03000A10[];
extern u8 gUnk_082EBC34[];
extern u8 gUnk_082E84DC[];
extern u8 gUnk_082E8A58[];
extern u8 gUnk_082F0CFC[];
extern u8 gUnk_082F8F0C[];
extern u8 gUnk_082EB118[];

extern u8 gUnk_06010000[];
void sub_0806CFB0(u16 *p, u32 q);

#define P8(o) (gUnk_03000A10[o])
#define P32(o) (*(u32 *)&gUnk_03000A10[o])

void sub_0800ED18(u16 *a, u16 *b)
{
    s32 b1, b2, a1, a2;
    u32 ctrl;
    s32 k;
    u8 *v6 = gUnk_06010000;
    P8(0x30) = 1;
    P8(0xB6) = 0;
    P8(0x39) = 0;
    P8(0x44) = 0;
    P8(0x32) = 0;
    P8(0x33) = 1;
    P8(0xCC) = 0;
    P8(0xD6) = 0;
    P32(0x14) = *a;
    DMA3_SET(gUnk_082EBC34, v6 + *b, ctrl = 0x84000080);
    b1 = *b;
    b1 += (k = 0x200);
    *b = b1;
    a1 = *a + 0x10;
    asm("" : "+r"(a1));
    P32(0x28) = (u16)a1;
    DMA3_SET(gUnk_082E84DC, v6 + *b, ctrl);
    b2 = b1 + 0x200;
    *b = b2; asm("" :: "r"(b2));
    a2 = a1 + 0x10;
    P32(0x2C) = (u16)a2;
    DMA3_SET(gUnk_082E8A58, v6 + *b, ctrl);
    *b = b2 + 0x200;
    a2 += 0x10;
    P32(0x1C) = (u16)a2;
    DMA3_SET(gUnk_082F0CFC, v6 + *b, 0x84000020);
    *b = b1 + 0x480;
    *a = a1 + 0x24;
    P32(0x48) = *a;
    DMA3_SET(gUnk_082F8F0C, v6 + *b, ctrl);
    *b = b1 + 0x680;
    *a = a1 + 0x34;
    P8(0xD7) = 3;
    P8(0xD8) = 0;
    P32(0xDC) = 0;
    P32(0xE0) = (u32)gUnk_082EB118;
    sub_0806CFB0(a, (u32)b);
    asm("" :: "g"(k));
    asm("" :: "g"(v6));
}
