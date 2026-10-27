/* The empty asm use of id after the first OR (code-free; listed in tools/agents/tricks.txt) keeps id live past
 * it, so regmove does not tie the OR output to id and the backward pass copies id instead (adds r0,r4,#0). */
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
        asm("" :: "r"(id));
        do { orset((u8 *)&p->x0B, *(u8 *)&p->x0B, 0xFF); } while (0);
    }
    p->x4C = -1;
    return 0;
}
