/* NONMATCHING: register allocation only. The ROM keeps type in r7, anim in r6, slot in r8 and the table address in r3;
 * ours swaps type/anim (r6/r7) and puts slot in r5, the table in r8 (and the OAM template words load in the other
 * order). Control flow, the slot search and both table searches match.
 * Tried (no better): all 120 declaration orders, one search loop with `if (anim == -1)` inside, a break-style slot
 * search, e walked in the slot search, e without initializer. */
#include "player.h"

/* an effect (gUnk_03000330: 5 of them, 0x5C bytes each) */
struct Effect {
    u16 x00;  /* index into gUnk_08707E30 */
    u8 x02;
    u8 pad03;
    s16 x04;  /* animation */
    u16 x06;
    u16 x08;
    u8 pad0A[2];
    u8 x0C;
    u8 pad0D[3];
    s32 x10;
    s32 x14;
    s32 x18;  /* x, 8.8 */
    s32 x1C;  /* y, 8.8 */
    s32 x20;
    s32 x24;
    u8 pad28[5];
    u8 x2D;  /* own slot */
    u8 pad2E[0xA];
    u32 x38;
    u32 x3C;
    struct OamData oam;  /* +40 */
    u32 x48;
    u32 x4C;
    u32 x50;
    u32 x54;
    u8 x58;  /* in use */
    u8 x59;
    u16 x5A;
};

struct EffectAnim {
    u32 x00;
    u32 x04;
    struct OamData *x08;
    u32 x0C;
    u8 pad10[8];
};

struct EffectType {
    struct EffectAnim *x00;
    u16 x04;  /* effect type id */
    u8 x06;   /* palette */
    u8 pad07;
    s16 x08;  /* default animation */
    u16 x0A;
    u8 pad0C[0x18];
};

extern struct Effect *gUnk_03000330;
extern u8 gUnk_03000334;
extern const struct EffectType gUnk_08707E30[];

void sub_08041B28(struct Effect *e);

/* spawns an effect of the given type id at (x, y) px; anim -1 = the type's default; returns its slot or 0xFF */
u8 sub_0804138C(u8 type, s16 anim, u16 x, u16 y)
{
    u8 slot, i;
    struct Effect *e = gUnk_03000330;
    const struct EffectType *t;
    struct EffectAnim *a;

    if (type > 0x12)
        goto fail;
    for (slot = 0; slot < 5 && gUnk_03000330[slot].x58 != 0; slot++)
        ;
    if (anim == -1) {
        t = gUnk_08707E30;
        for (i = 0; i < 19; i++, t++) {
            if (t->x04 == type) {
                type = i;
                anim = gUnk_08707E30[type].x08;
                break;
            }
        }
    } else {
        t = gUnk_08707E30;
        for (i = 0; i < 19; i++, t++) {
            if (t->x04 == type) {
                type = i;
                break;
            }
        }
    }
    if (i == 19) {
    fail:
        return 0xFF;
    }
    e = &gUnk_03000330[slot];
    e->x58 = 1;
    e->x59 = 1;
    e->x5A = 0;
    t = &gUnk_08707E30[type];
    a = &t->x00[anim];
    e->x2D = slot;
    e->x00 = type;
    e->x04 = anim;
    e->x06 = t->x0A;
    e->x18 = x << 8;
    e->x1C = y << 8;
    e->x10 = e->x20 = x << 8;
    e->x14 = e->x24 = y << 8;
    e->oam = *a->x08;
    e->oam.paletteNum = t->x06;
    e->oam.x = e->x18 >> 8;
    e->oam.y = e->x1C >> 8;
    e->x4C = a->x04;
    e->x54 = a->x0C;
    e->x50 = (u32)a->x08;
    e->x48 = a->x00;
    e->x38 = 0;
    e->x3C = 0;
    e->x0C = 0;
    e->x02 = 0;
    e->x08 = 0;
    sub_08041B28(e);
    gUnk_03000334++;
    return slot;
}
