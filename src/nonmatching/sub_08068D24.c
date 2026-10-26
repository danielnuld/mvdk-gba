/* NONMATCHING: ldrh r1 + lsls/asrs of x04 not reproduced. With plain o->x04 in both conditions and both inner tests, gcse/PRE puts the ldrh copy in both condition blocks exactly as the ROM (ldrsh r0 then ldrh r1), 8 diff lines left: the inner `cmp r1, #0x1a` comes without the lsls/asrs, because combine folds (sign_extend (reg:HI)) == 0x1A into a plain compare. Assigning a local in the conditions, s16/s32/u16 locals per arm, (s16)/(u16) casts: worse. The PRE reaching reg is (reg:HI 108), set in both condition blocks; combine still turns (compare (sign_extend (reg:HI 108)) 26) into (compare (subreg:SI (reg:HI 108)) 26). Also tried: a switch on x04 (no PRE then, ldrsh in the arms), (s16)(u16)/(s16)*(u16 *)&/(s32) casts on the inner test, a u16/s16 local assigned in the conditions with (s16)v inner tests */
#include "obj20.h"

void sub_08068D24(struct Player *o)
{
    if ((o->x54 == 0x14 && o->x04 != 0x1A) || (o->x54 == 0x1E && o->x04 == 0x1A)) {
        if (o->x00 == 0x87) {
            if (o->x04 == 0x1A) {
                struct World *w = gUnk_030006E4;
                sub_0804A748((u8 *)w + 0x18, o, 0x1B, o->x40, w->x11, &gUnk_086660E0[w->x1AC]);
            } else {
                struct World *w = gUnk_030006E4;
                sub_0804A748((u8 *)w + 0x18, o, 0x11, o->x40, w->x11, &gUnk_086660E0[w->x1AC]);
            }
        } else {
            if (o->x04 == 0x1A) {
                struct World *w = gUnk_030006E4;
                sub_0804A748((u8 *)w + 0x18, o, 0x1B, o->x40, w->x11, &gUnk_086660E0[w->x1AD]);
            } else {
                struct World *w = gUnk_030006E4;
                sub_0804A748((u8 *)w + 0x18, o, 0x11, o->x40, w->x11, &gUnk_086660E0[w->x1AD]);
            }
        }
    }
}
