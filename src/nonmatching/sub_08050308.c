/* NONMATCHING: 6 diff lines (was 40): only the second abs difference d lands in r2 (ROM r1), because the m->x temp
 * prefers r0/r1 and global alloc keeps other pseudos off a preferred register. Round 7: `g = &gUnk_030019AC` used for
 * the first two loads removes the GCSE copy; block-scoped m/t per check with a goto to the hit code gives the ROM's
 * register classes; g's set wrapped in 6 nested do { } while (0) raises its priority above the t's (3 refs / 34 insns
 * vs 3 / 6) so g gets r2. Tried: an mx local (d then right, t/const swapped: 8), d set inside the condition (14),
 * d in the first check too (38).
 * Round 8 (-dg): d (pseudo 50) is allocated before m->x (51, prefers r0/r1) with equal priority, so d avoids r1. No d
 * (expression repeated): d fixed but t/const swap (8); with that, t do-while (12), t/m swap or shared with check 1
 * (16-42), const as a local or inline param (8). On d: d = m->x; d -= t (24), d declared first or at function scope,
 * (*g)->x, one use of d replaced by the expression, d reassigned in the else arm (6-26): no gain.
 * Round 11 (-dg): allocno order 50 (d) before 51 (m->x) is a regno tie at equal priority.  lifts 51 first: d gets r1, but then t (47) takes r2 and the -0x800 reload goes to r3 (t/const swap, 8).
 * The ROM needs t to skip r2 with d in r1; d inside a statement expression (20), else-arm do-while (8-12): no gain. */
#include "player.h"

struct AnimEntry;

extern u32 gUnk_03001A1C;
extern struct Player *gUnk_030019AC;
extern u8 gUnk_030003AD;
extern struct AnimEntry gUnk_080B77F4[];
extern u8 gUnk_030003AC;

u8 sub_080527DC(struct Player *p);
u8 sub_08052A64(struct Player *p);
void sub_080410B4(s32 slot, s32 sound, s32 c);
void sub_0804A644(struct Player *p, s16 a, u8 b, u8 c, struct AnimEntry *e);

void sub_08050308(struct Player *p)
{
    struct Player **g;

    if (sub_080527DC(p) || sub_08052A64(p))
        return;
    if (!(gUnk_03001A1C & 0x2000))
        return;
    do { do { do { do { do { do { g = &gUnk_030019AC; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
    {
        struct Player *m = *g;
        s32 t = p->y - 0x1000;
        if (m->y - t >= 0 ? m->y - t <= 0x500 : t - m->y <= 0x500) {
            struct Player *m = *g;
            s32 t = p->x - 0x800;
            s32 d = m->x - t;
            if (d >= 0 ? d <= 0x17FF : t - m->x <= 0x17FF)
                goto hit;
        }
    }
    return;
hit:
    sub_080410B4(p->x3D, 0xED, 0);
    {
        struct Player *m = gUnk_030019AC;
        s32 t = p->x - 0x800;
        if (m->x - t < 0)
            sub_0804A644(p, 1, 0, gUnk_030003AD, gUnk_080B77F4);
        else
            sub_0804A644(p, 1, 1, gUnk_030003AD, gUnk_080B77F4);
    }
    gUnk_030003AC = 1;
}
