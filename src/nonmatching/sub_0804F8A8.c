/* NONMATCHING: only the x43 store: ROM movs r1,#0xFF; adds r0,r4,#0 (copy of the early ldrb); orrs r0,r1; strb via r2=ip; ours ties the orr output to id (orrs r4,r0, k in r0). Round 7: o = &gPlayer[*(l = &p->x43)] fixes the ldr gPlayer order; a block-scoped u32 k = 0xFF shared by both ORs stops the front-end fold (id | 0xFF in u8 is all ones); do { } while (0) around the box test gives o r2 / id r4. Tried: id u8/s32, k u8/s32, k | id, statement temps, s8 *l stores (become -1), id |= k */
#include "player.h"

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
        {
            u32 k = 0xFF;
            *(u8 *)l = id | k;
            p->x0B = p->x0B | k;
        }
    }
    p->x4C = -1;
    return 0;
}
