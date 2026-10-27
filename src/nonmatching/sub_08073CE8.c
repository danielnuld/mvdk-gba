/* NONMATCHING: logic complete, registers differ only (ROM: q=data+0x20 in ip, 0x04000070 pointer in r8; ours swapped). A "vu16 *cnt = 0x04000070" local for the 0x20 store (set after sp =) gets ip/r8 right but moves the mov r8 before q and swaps r1/r2 in the last loop (16 lines); statement-order permutations no better.
 * Round 4: *q++ in the last loop gives q a low register (18 lines); a cnt local at every position / for the 0x60/0xA0 stores: 16 lines at best.
 * Round 7: q has priority 2/27 vs the hoisted 0x04000070 copy's 3/40 (-dg), so the copy wins ip. do-while(0) around q's set/uses changes the code (38-42 lines); declaration order: no effect; even register asm("ip") on q: 16 lines.
 * Round 8: q = data; q += 0x10 (more refs) or do { q = ...; } while (0) gives q priority over the copy but then q also
 * outranks sp / the 0x20 constant (38-76 lines); &data[0x10], 0x10 + data, (u8 *)data + 0x20: same 20 lines. */
#include "../lib2/snd.h"

void sub_08073E1C(void);

void sub_08073CE8(u16 *data, s32 a, s32 b)
{
    s32 hi;
    s32 lo;
    s32 i;
    s32 j;
    vu16 *wave;
    u16 *q;
    struct S *sp;

    sub_08073E1C();
    gUnk_03000840.idx = 0;
    gUnk_03000840.delay = data[0x14];
    gUnk_03000840.song = (struct SSong *)data;
    hi = a >> 4;
    if (hi > 7)
        hi = 7;
    lo = hi;
    if (b <= 0x3F)
        lo = (lo * b) >> 6;
    else if (b > 0x40)
        hi = (hi * (0x80 - b)) >> 6;
    gUnk_03000840.x02 = (hi << 4) | lo;
    *(vu16 *)0x04000070 = 0x60;
    i = 0;
    sp = &gUnk_03000840;
    q = data + 0x10;
    do {
        wave = (vu16 *)0x04000090;
        j = i + 8;
        for (; i < j; i++)
            *wave++ = data[i];
        *(vu16 *)0x04000070 = 0x20;
    } while (i <= 15);
    *(vu16 *)0x04000070 = 0xA0;
    for (i = 0; i < 3; i++) {
        s32 v = q[i] << 9;
        gUnk_03000840.ch[i].cur = v;
        gUnk_03000840.ch[i].tgt = v;
    }
    REG_SOUNDCNT_L &= 0xFF00;
    REG_SOUNDCNT_L |= sp->x02;
    sp->state = 2;
}
