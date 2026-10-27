/* NONMATCHING: stack slots swapped (ROM: fill word at sp, 4-byte out buffer at sp+4; ours the reverse in every declaration order tried); rest identical. Cause (agent11): the scalar fill is an ADDRESSOF var, put on the stack by purge_addressof after everything else, so it always lands above buf. `volatile u32 fill` declared before buf gives the ROM slots, but loop.c then hoists buf's sp+4 into r5 (56 lines); block-scoped/array/struct fill, scalar buf: no change. Two ADDRESSOF scalars (u32 fill; u8/u32 buf) get slots in reverse declaration order (buf declared first gives the ROM slots, as volatile fill does) but the same sp+4 hoist; the ROM keeps `add rX, sp, #4` at each use. u8 buf[4] is BLKmode: allocated at its declaration, before any ADDRESSOF var, so it always gets sp
 * Round 7: the sp+4 hoist is gcse (insn `reg = fp + 4` becomes a PRE copy), not loop.c: goto loops keep it; a `u8 *b = buf` before the loops, block-scoped buf per loop with a block-scoped volatile fill in the DMA block, u32 buf[1] declared before fill: 56-76 lines. */
#include "global.h"

extern s8 gUnk_03000B80;
extern u8 gUnk_03000B58;
extern u16 gUnk_030002D0;
extern u16 gUnk_03001930;
extern u16 gUnk_0300192C;
extern u8 gUnk_03000EA0[];

u8 sub_0800FE2C(u8, u8, u8, u8 *);
u8 sub_08014C6C(void);
u8 sub_08014AB8(void);
void sub_08036D3C(void);
void sub_080363D8(s8, s8, u8);
void sub_08036564(s8, s8);
void sub_080366D0(void);
void sub_080367C0(void);
void sub_08035CCC(u8, u8, u8, u16);
void sub_08036858(u8);
void sub_0801B4BC(void);

void sub_08036F28(void)
{
    u32 fill;
    u8 buf[4];
    u8 id;
    u8 n;
    u8 i;
    volatile u32 *dma;

    if (gUnk_03000B80 == 2)
        id = gUnk_03000B58;
    else
        id = gUnk_03000B58 + 6;
    gUnk_030002D0 = 0;
    gUnk_0300192C = gUnk_03001930 = 0;
    fill = 0xA0;
    dma = (volatile u32 *)0x040000D4;
    dma[0] = (u32)&fill;
    dma[1] = (u32)gUnk_03000EA0;
    dma[2] = 0x85000100;
    dma[2];
    sub_08036D3C();
    n = sub_08014C6C();
    for (i = 0; i < 6; i++) {
        sub_0800FE2C(2, i, 0, buf);
        if (n > i)
            sub_080363D8(id, i, buf[0]);
    }
    for (; i < 12; i++) {
        sub_0800FE2C(3, i - 6, 0, buf);
        if (n > i)
            sub_080363D8(id, i, buf[0]);
    }
    sub_08036564(id, gUnk_03000B58);
    sub_080366D0();
    sub_080367C0();
    sub_08035CCC(0x28, 0x1A, 2, sub_08014AB8());
    sub_08036858(id);
    dma = (volatile u32 *)0x040000D4;
    dma[0] = (u32)gUnk_03000EA0;
    dma[1] = 0x07000000;
    dma[2] = 0x84000100;
    dma[2];
    sub_0801B4BC();
}
