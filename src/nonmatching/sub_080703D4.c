/* NONMATCHING: body matches; hi-reg assignment swapped (count ptr r8 / -1 in sb vs ROM sb / r8) and the two post-call
 * tails get cross-jumped here but not in the ROM. Why the ROM keeps them apart: each tail ends with the reload
 * `ldr rX, =gUnk_03001994; mov sb, rX`, and reload's round-robin gave it r1 in one tail and r0 in the other, so the
 * tails differ; ours uses the same scratch register in both. continue/separate-if/s32 slot variants do not change it.
 * Round 9: extern u16 arrays for 0x0300080C/0x03000814 make it worse (93 -> 145: addresses hoisted to high regs);
 * do-while(0) nesting (1/3/5) on each statement and E40 increment variants (+=1, pointer, ++x) do not change it.
 * The tail load is not a reload: -dg shows a gcse-inserted (set r0 (mem .LC0)) then r8 = r0 (local-alloc pseudo).
 * Round 10: the spawn arms as a static inline returning 1 on -1 (same code, 93); the two halves still cross-jump to one bl
 * (the ROM keeps 2 bl, its tails differ only by r0/r1 in the reload).
 * Round 11: calling through an s32-returning cast in one half splits the bl (80 raw) but its post-call tail still jumps
 * into the other half; not kept.
 * Round 12 (93 -> 68): an empty asm("" :: "r"(i)) after the first half's gUnk_03001E40[i]++ keeps the two halves
 * apart (two bl as in the ROM) but drops that tail's `ldr; mov sb` reload of &gUnk_03001994 (it jumps to the loop end
 * instead) and both calls now get an extra lsrs/lsls (s8)(u8) pair; the r8/sb swap is unchanged. slot as s32 (88),
 * s32/u8 return prototypes (68): no better.
 * Round 13 (68 -> 50): s8 locals are promoted zero-extended (arm PROMOTE_MODE), hence the extra lsrs/lsls: slot is an
 * s32 (= the s8 call result); the -1 kept in r8 is `m1 = -1; asm("" : "+r"(m1));` at the loop top (non-volatile asm,
 * hoisted to the preheader by loop.c) compared as `slot == m1`; this also fixes the r8/sb swap. Left: reload registers
 * for the address constants 0x0300080C/0x03000814 (ROM: r0, the output of the add, every time; ours r1/r4/r3),
 * `movs r0,#0; mov ip,r0` (ours r4), the first half's `ldr; mov sb` tail and the second half's `adds r1,#8` (cse
 * derives 0x814 from 0x80C).
 */
#include "player.h"

extern u8 gUnk_03001994;
extern u32 gUnk_03001A1C;
extern u16 gUnk_03000800[];
extern u8 gUnk_03000806[];
#define gUnk_0300080C ((u16 *)0x0300080C)
#define gUnk_03000814 ((u16 *)0x03000814)
extern u8 gUnk_0300081A[];
extern u8 gUnk_03001E40[];
extern struct Player *gPlayer;

s8 sub_08038DF4(u32, u32, u32, u16, u16, u32);

void sub_080703D4(void)
{
    u8 i;
    s32 m1;
    for (i = 0; i < gUnk_03001994; i++) {
        m1 = -1; asm("" : "+r"(m1));
        if (gUnk_03001A1C & 0x2000) {
            s32 t = gUnk_03000800[i] + 1;
            s32 slot;
            gUnk_03000800[i] = t;
            if (gUnk_03000806[i] && (u16)t != 0) {
                gUnk_03000806[i] = 0;
                gUnk_03000800[i] = 0;
                if (gUnk_0300081A[i])
                    slot = sub_08038DF4(0x14, 0xBB, 1, gUnk_0300080C[i] + 0xC, gUnk_03000814[i] + 6, 0);
                else
                    slot = sub_08038DF4(0x14, 0xBB, 0, gUnk_0300080C[i] + 2, gUnk_03000814[i] + 6, 0);
                if (slot == m1)
                    return;
                gPlayer[slot].x48 = i;
                gUnk_03001E40[i]++;
                asm("" :: "r"(i));
            } else if (gUnk_03000800[i] > 600 && (s8)gUnk_03001E40[i] < 2) {
                gUnk_03000800[i] = 0;
                if (gUnk_0300081A[i])
                    slot = sub_08038DF4(0x14, 0xBB, 1, gUnk_0300080C[i] + 0xC, gUnk_03000814[i] + 6, 0);
                else
                    slot = sub_08038DF4(0x14, 0xBB, 0, gUnk_0300080C[i] + 2, gUnk_03000814[i] + 6, 0);
                if (slot == m1)
                    return;
                gPlayer[slot].x48 = i;
                gUnk_03001E40[i]++;
            }
        }
    }
}
