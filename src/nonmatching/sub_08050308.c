/* NONMATCHING: register allocation only: the &gUnk_030019AC address is kept in r5 (ROM: r2) and m/t/d use
 * r3/r2/r3 (ROM: r1/r3/r1); the code shape matches. .greg: the address is a GCSE copy (`reg73 = reg35`, inserted after
 * the first subtraction) that global alloc puts in r5; in the ROM it shares the original's register, so no copy. 48
 * statement/declaration orders, early-return, block-scoped and static-inline Near() forms do not fix it. */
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
    struct Player *m;
    s32 t;

    if (sub_080527DC(p) || sub_08052A64(p))
        return;
    if (!(gUnk_03001A1C & 0x2000))
        return;
    m = gUnk_030019AC;
    t = p->y - 0x1000;
    if (m->y - t >= 0 ? m->y - t <= 0x500 : t - m->y <= 0x500) {
        m = gUnk_030019AC;
        t = p->x - 0x800;
        if (m->x - t >= 0 ? m->x - t <= 0x17FF : t - m->x <= 0x17FF) {
            sub_080410B4(p->x3D, 0xED, 0);
            m = gUnk_030019AC;
            t = p->x - 0x800;
            if (m->x - t < 0)
                sub_0804A644(p, 1, 0, gUnk_030003AD, gUnk_080B77F4);
            else
                sub_0804A644(p, 1, 1, gUnk_030003AD, gUnk_080B77F4);
            gUnk_030003AC = 1;
        }
    }
}
