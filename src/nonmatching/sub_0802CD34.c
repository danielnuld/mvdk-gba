/* NONMATCHING: only the high regs of two loop-hoisted addresses are swapped (ROM &B90 in sb, &D78 in r8; ours r8/sb): both have 3 refs, &B90 lives 70 insns and &D78 74 in the -dg dump so &B90 is allocated first. The else arms as one block ending in return 0 and the (i * sizeof + base) entity pointer fixed the layout and the add order
 * Round 7: do { } while (0) around the ex load, the hit-branch D78 stores, the abs test; block-scoped integer base for e; 1..9-global unused static inline (.LCn shift): no change or worse.
 * Round 8: do { } while (0) (1-3 levels) around the e computation, with or without an integer base: 96-128 (r5-r7 and
 * the push change); block-scoped integer base alone 29; sel = &gUnk_03000B90 local (35), a struct Ent **pd local (122-142),
 * sizeof * i or (s32)i * 24 (10). The permuter fails on this file (pycparser output: "conversion to non-scalar type"). */
#include "player.h"

struct Ent {
    s32 x00;
    s32 x04;
    u8 pad[8];
    u8 x10[8];
};

struct Sel {
    u8 pad[0x10];
    s16 x10;
};

extern u16 gUnk_030009E0;
extern u8 gUnk_030009D0;
extern u8 gUnk_03000D84;
extern struct Sel gUnk_03000B90;
extern u8 *gUnk_03000D88;
extern struct Ent *gUnk_03000D78;
extern u8 gUnk_03000D90[];
extern u8 gUnk_03000D80;
extern s32 gUnk_03000D60;
extern s32 gUnk_03000D70;
extern s32 gUnk_03000D64;
extern struct Player *gUnk_03000D7C;
extern s32 gUnk_03000D54;
extern s32 gUnk_03000D6C;
extern struct Player *gUnk_030019AC;
extern u8 gUnk_03000D58[];

s32 sub_08071990(u32, u32, u32, u32, u32, u32, u32);
void sub_0804138C(u32, u32, u32, u32);

u8 sub_0802CD34(struct Player *p)
{
    s16 i;
    s32 px = p->x >> 8;
    s32 ground = gUnk_030009E0 << 8;

    if (!(gUnk_030009D0 & 0x10))
        return 0;
    if (p->y > ground)
        return 0;
    if (ground - p->y > 0x1000)
        return 0;
    if (gUnk_03000D84 != 0)
        return 0;
    for (i = 0; i < gUnk_03000D88[gUnk_03000B90.x10]; i++) {
        s32 ex = gUnk_03000D78[i].x00 >> 8;
        if ((px - ex >= 0 ? px - ex : ex - px) == 0) {
            struct Ent *e = (struct Ent *)(i * sizeof(struct Ent) + (u32)gUnk_03000D78);
            u8 *cnt = &gUnk_03000D90[i];

            if (e->x10[*cnt] != 0) {
                p->x = e->x00;
                gUnk_03000D80 = i;
                gUnk_03000D60 = gUnk_03000D78[gUnk_03000D80].x00;
                gUnk_03000D70 = ground - gUnk_03000D78[gUnk_03000D80].x04;
                gUnk_03000D64 = ground;
                sub_08071990(0x70, 8, 0x10, 0x40, 0, 0x80, 0);
                gUnk_03000D84 = 1;
                gUnk_03000D7C = p;
                gUnk_03000D54 = p->y;
                gUnk_03000D6C = gUnk_030019AC->y;
                sub_0804138C(0xC, 0, (u16)(p->x >> 8), (u16)(p->y >> 8));
                (*cnt)++;
                if (*cnt > 7)
                    *cnt = 0;
                return 1;
            } else {
                if (gUnk_03000D58[i] == 0) {
                    gUnk_03000D58[i] = 1;
                } else {
                    gUnk_03000D58[i]--;
                    if (gUnk_03000D58[i] == 0) {
                        (*cnt)++;
                        if (*cnt > 7)
                            *cnt = 0;
                    }
                }
                return 0;
            }
        }
    }
    return 0;
}
