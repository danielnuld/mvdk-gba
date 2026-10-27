/* NONMATCHING: one instruction. Where the flags word is read a second time (f = a->x1C, 0x08041E3A) the ROM loads
 * it into r0 and copies it to r5 (ldr r0, [r5, #0x1c]; adds r5, r0, #0); here the load goes straight to r5 (expand
 * already loads into f's pseudo, so combine is not the cause), so the code is 2 bytes short and the pool loads shift.
 * Tried: u32/s32 field and variable, no variable (a->x1C at every test), a copy through a block-scoped temp, an inline
 * helper taking the flags, const fields, a bitfield union, a volatile read, `if ((f = a->x1C) < 0)`, a->x1C instead of
 * f in any subset of the later tests, f set at the end of each arm of the else-if chain.
 * Round 7: the ROM pair "ldr r0; adds r5, r0, #0" is the gcse/PRE shape (load into a temp, copy into the reaching reg); with no f local and EffectCmd.x1C or Effect.x38 typed long/unsigned long (different alias set) PRE does fire but combine folds the copy away. Also tried: f assigned before the else-if chain and again after, an inline getter returning a->x1C, permuter 1500 s (only behaviour-changing outputs).
 * Round 11: do-while(0) around f = a->x1C or its first test, a volatile read into a block temp then f = t, the parameter itself reused as f (s32 aa, a = (struct EffectCmd *)aa): all 6 (combine still folds the temp). */
#include "player.h"

struct EffectAnim {
    u8 pad_00[8];
    u32 x08;
};

struct EffectState {
    struct EffectAnim *x00;
    u32 x04;
    struct OamData *x08;
    u32 x0C;
    u8 pad_10[8];
};

struct EffectType {
    struct EffectState *x00;
    u8 pad_04[6];
    u16 x0A;
    u8 pad_0C[0x18];
};

struct EffectCmd {
    u8 pad_00[0x16];
    s16 x16;
    s16 x18;
    u8 pad_1A[2];
    s32 x1C;
};

struct Effect {
    u16 x00;
    u8 x02;
    u8 x03;
    u16 x04;
    u8 pad_06[2];
    u16 x08;
    u8 pad_0A[6];
    s32 x10;
    s32 x14;
    s32 x18;
    s32 x1C;
    u8 pad_20[0xD];
    u8 x2D;
    u8 pad_2E[0xA];
    u32 x38;
    u32 x3C;
    struct OamData oam;
    struct EffectAnim *x48;
    u32 x4C;
    struct OamData *x50;
    u32 x54;
};

extern const struct EffectType gUnk_08707E30[];
extern u32 gUnk_03001A1C;
extern u32 gUnk_03001968;
extern u8 gUnk_03001A60;

void sub_08041B28(struct Effect *e, struct EffectState *st);

void sub_08041C98(struct Effect *e, struct EffectCmd *a, u16 idx)
{
    struct EffectState *st;
    s32 f;

    if (gUnk_08707E30[e->x00].x0A <= (s16)idx)
        return;
    if (a->x1C & 0x40000000)
        gUnk_03001A1C |= 0x8000;
    st = &gUnk_08707E30[e->x00].x00[(s16)idx];
    e->x04 = idx;
    if (a->x1C & 8) {
        if (a->x1C & 0x20) {
            e->x18 = e->x10;
            e->x1C = e->x14;
        } else if (a->x1C & 0x400000) {
            e->x18 += a->x16;
            e->x1C = (e->x1C + a->x18) & ~0xFF;
        } else {
            e->x18 = a->x16;
            e->x1C = a->x18;
        }
    }
    e->oam = *st->x08;
    e->oam.x = e->x18 >> 8;
    e->oam.y = e->x1C >> 8;
    e->x4C = st->x04;
    e->x54 = st->x0C;
    e->x50 = st->x08;
    e->x48 = st->x00;
    if (a->x1C & 0x10000)
        gUnk_03001A1C |= 0x2000;
    if (a->x1C & 0x20000)
        gUnk_03001A1C |= 0x10000;
    if (a->x1C & 0x40000)
        gUnk_03001A1C |= 0x20000;
    if (a->x1C & 0x80000)
        gUnk_03001A1C |= 0x40000;
    if (a->x1C & 0x2000) {
        gUnk_03001A1C |= 0x1000;
        gUnk_03001968 = e->x2D;
        gUnk_03001A60 = 0x32;
    } else if (a->x1C & 0x4000) {
        gUnk_03001A1C |= 0x4000;
    } else if (a->x1C & 0x8000) {
        gUnk_03001A1C |= 0x800;
    }
    f = a->x1C;
    if (f < 0)
        e->x38 &= ~0x2000000;
    if ((f & 0x200) || (st->x00->x08 & 0x40000000)) {
        if (!(f & 0x4000000))
            e->x38 |= 0x40000000;
    } else if (e->x38 & 0x40000000) {
        if (++e->x02 >= e->x03)
            e->x02 = 0;
        e->x38 &= ~0x40000000;
    } else {
        e->x38 &= ~0x40000000;
        e->x02 = 0;
    }
    if (f & 0x2000000)
        e->x08++;
    else
        e->x08 = 0;
    e->x3C = 0;
    sub_08041B28(e, st);
}
