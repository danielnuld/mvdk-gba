/* NONMATCHING: register allocation only. The ROM computes the difference into r0
 * (subs r0, r1, r0; asrs r0, r0, #8; adds r0, #7; asrs r0, r0, #3); this gives
 * subs r1, r1, r0 ... asrs r0, r1, #3. The `if (slot > 19) return 0;` forms get the
 * pointer in r1 instead (ldr r1, [r1, #0x64]). */
#include "player.h"

/* the object's hitbox height in 8-pixel tiles, rounded up; 0 for a bad slot */
s32 sub_08040DCC(u8 slot)
{
    struct Player *p = &gPlayer[slot];

    return slot < 20 ? (((((s16 *)p->x64)[1] - ((s16 *)p->x64)[0]) >> 8) + 7) >> 3 : 0;
}
