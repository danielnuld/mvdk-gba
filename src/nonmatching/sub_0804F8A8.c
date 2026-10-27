/* NONMATCHING: 7 diff lines (11 before round 8): only the x43 store. ROM: movs r1,#0xFF; adds r0,r4,#0 (copy of the
 * early ldrb id); orrs r0,r1. Ours: orrs r4,r1: regmove's forward pass ties the OR output to id because id dies there
 * (-dN). Round 8: both ORs through the orset inline give the x0B OR and k in r1 as in the ROM. The ROM's reload copy of
 * id needs regmove to leave the insn alone, or id still live after the OR (then it becomes copy_src); a
 * do { } while (0) between the OR and its store stops the tie, but regmove then copies k (not dead) instead and the
 * x0B tail stops cross-jumping (20 lines).
 * Round 7: o = &gPlayer[*(l = &p->x43)] fixes the ldr gPlayer order; a block-scoped u32 k = 0xFF shared by both ORs
 * stops the front-end fold (id | 0xFF in u8 is all ones); do { } while (0) around the box test gives o r2 / id r4.
 * Tried: id u8/s16/s32, k u8/s32, k | id, statement temps, s8 *l stores (become -1), id |= k, id = 0 / id-- after,
 * u16 v:8 / u32 v:8 bitfields (fold to constant stores), p->x43 = id | 0xFF as in sub_0803FE08 (worse). */
#include "player.h"

static inline void orset(u8 *d, u32 v, u32 k) { *d = v | k; }

u8 sub_0804F8A8(struct Player *p)
{
    struct Player *o;
    s8 *l;
    u32 id;
    o = &gPlayer[*(l = &p->x43)];
    id = *(u8 *)l;

    if (*l < 0) {
        p->x0B = 0xFF;
    } else {
        do {
        if (p->boxRight >= o->boxLeft && p->boxLeft <= o->boxRight)
            return 1;
        } while (0);
        orset((u8 *)l, id, 0xFF);
        orset((u8 *)&p->x0B, *(u8 *)&p->x0B, 0xFF);
    }
    p->x4C = -1;
    return 0;
}
