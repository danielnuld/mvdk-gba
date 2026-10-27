/* NONMATCHING: registers only. Hoisted loop invariants get different priorities: ROM arm 2 gives r8=054, sb=0820, sl=1 (and hoists 0820 before 054), arm 1 sl=0820, sb=054 with 1 rematerialized; ours ranks 1 above 0820. Prototype types and a table pointer local do not fix it. Detail (-dL/-dg): loop.c hoists 0850, 054, 0868, 0820 and (2nd loop pass) the constant 1; in arm 1 const 1 (7 refs, live 196) beats 0820 (7 refs, live 198) for the last high reg, ROM gives it to 0820. ROM hoisting 0820 before 054 means 0820 is referenced before gUnk_03000054 in the loop body RTL. s32 v, (1 ^ v), prototype types, a static inline per loop: no help. Round 7: -dL shows the constant 1 hoisted in loop pass 2 of both loops (savings 3, life 3; arm 1 loop 101 insns, arm 2 99); the ROM arm 1 rematerialises it, i.e. pass 2 must not move it there (needs ~118 insns or savings 2 in arm 1). Front-end-equivalent rewrites of (s8)(v ^ 1), v, the bounds give identical RTL. Round 9: do { } while (0) around 1-2 calls (155+), if (v != 2) arm order (182+): worse. */
#include "global.h"

struct Slot {
    s16 x;
    s16 y;
    u8 pad[0x14];
};

extern u8 gUnk_0300005D;
extern struct Slot gUnk_08078820[];
extern struct Slot gUnk_08078868[];
extern u8 gUnk_08078850[];
extern u16 gUnk_03000054[];
extern u8 gUnk_03000066[];

void sub_080137A0(void *f, u16 tile, u8 idx, s32 pal, u8 flip, s16 x, s16 y);

void sub_0801456C(void)
{
    s16 i;
    s16 v;

    if (gUnk_0300005D != 0) {
        for (i = 0; i < 3; i++) {
            if (gUnk_03000066[i] != 0) {
                v = gUnk_03000066[i] - 1;
                if (v == 2) {
                    sub_080137A0(gUnk_08078850, gUnk_03000054[0], 0, 3, 0, gUnk_08078868[i].x, gUnk_08078820[i].y);
                    sub_080137A0(gUnk_08078850, gUnk_03000054[0], 0, 3, 1, gUnk_08078868[i].x + 0x10, gUnk_08078820[i].y);
                } else {
                    sub_080137A0(&gUnk_08078820[v], gUnk_03000054[1], 0, (s8)(v ^ 1), 0, gUnk_08078868[i].x, gUnk_08078820[i].y);
                    sub_080137A0(&gUnk_08078820[v], gUnk_03000054[1], 0, (s8)(v ^ 1), 1, gUnk_08078868[i].x + 0x10, gUnk_08078820[i].y);
                }
            }
        }
    } else {
        for (i = 0; i < 3; i++) {
            if (gUnk_03000066[i] != 0) {
                v = gUnk_03000066[i] - 1;
                if (v == 2) {
                    sub_080137A0(gUnk_08078850, gUnk_03000054[0], 0, 3, 0, gUnk_08078820[i].x, gUnk_08078820[i].y);
                    sub_080137A0(gUnk_08078850, gUnk_03000054[0], 0, 3, 1, gUnk_08078820[i].x + 0x10, gUnk_08078820[i].y);
                } else {
                    sub_080137A0(&gUnk_08078820[v], gUnk_03000054[1], 0, (s8)(v ^ 1), 0, gUnk_08078820[i].x, gUnk_08078820[i].y);
                    sub_080137A0(&gUnk_08078820[v], gUnk_03000054[1], 0, (s8)(v ^ 1), 1, gUnk_08078820[i].x + 0x10, gUnk_08078820[i].y);
                }
            }
        }
    }
}
