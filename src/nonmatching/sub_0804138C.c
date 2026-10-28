/* NONMATCHING: 284 -> 224 (36 -> 8 lines with registers normalised; round 10). do { } while (0) on the statements
 * below (greedy, scored on raw + register-normalised diff: raw-only greedy reaches 148 by reshaping the search loops)
 * gives the ROM's anim (r6), slot (r8), 0x5C (r2) and slot-loop code. Left: type is r4 (ROM r7), the table address
 * r7 (ROM r3), type << 16 r3 (ROM r5), the &gUnk_03000330 loop copy r5 (ROM r4), which shifts the later temps.
 * Earlier: all 120 declaration orders, one search loop with `if (anim == -1)` inside, a break-style slot search, e
 * walked in the slot search, e without initializer; a tbl local, chained zero stores: no change.
 * Round 12 (224 -> 198): an empty `asm("" :: "r"(type))` after the paletteNum store and a do-while(0) on `e->x59 = 1`
 * (insertion search) give the ROM table address r3 and loop copy r4; left: type r5 / type << 16 r7 (ROM r7 / r5) and
 * the first table compare reads through the copy (ROM: the table register). An explicit `u16 id = type` for the
 * compares (plain or do-while): 262; a u32 type parameter copied to u8: 226.
 * Round 13: type is pseudo 22 (prio 1.2), type << 16 a loop-hoisted pseudo (0.22): the ROM order needs type below
 * it. Using a separate `k = i` for the post-search uses (type then dies after the search): 204 (type r4, k r6);
 * a do-while level search on it: 198, register-normalised diff worse (12 vs 8). An explicit tk = type << 16: 204+.
 * Round 14: type (pseudo 22, 36 refs from the do-while nests) must drop below type << 16 (0.22): empty asm("")
 * fillers before asm(type) to raise its live_length (2-900): no better (198-260; fillers also stretch the others).
 * Round 15: not worked beyond reading the -dg dump (type 22 has no hard-reg preferences; it takes r5 only because
 * r5/r6 are still free when it is allocated: anim 27 and type << 16 280 must come first).
 * Round 16: plain rewrite (no do-while/asm, indexed `for (i = 0; i < 19; i++) if (table[i].x04 == type)`): 270, the
 * index is not strength-reduced (u8 i is no biv); `do { t = table; } while (0); for (...; i++, t++)` plain: 256 with the
 * same register-normalised diff as this draft (12), hc.py do-while levels on it: 210. A `tbl` local for the table
 * (init at the top / before the anim test): t merges into tbl, 284. Not kept.
 * Round 17 (198 -> 168, normalised 12 -> 20): the ROM has two zeros (SI r5 for x5A/x38/x3C/x08, QI sb for x0C/x02):
 * u32 z / u8 zb each set to 0 through asm("" : "+r") after the x59 store; asm("" :: "r"(type)) at the end (type now r7 as
 * in the ROM); asm("" :: "r"(z)) after the x1C store; an address-taken label + asm("" :: "g"(z)) before the call
 * makes z global (r5 as in the ROM; as a local it took r3 and pushed the table into r5). Left: t (46) takes r3 and
 * the table r4 (ROM t r4, table r3), the oam DImode copy in r0:r1 (ROM r2:r3, a in r1), zero sets scheduled
 * together (ROM: movs r5, #0 before the x58 store). z set before the x58 store: 162 raw / 24 normalised.
 * Round 18 (unchanged, 168): the tail differs only because t is r3 and the table r4 (ROM: table r3, t r4: with t in r4
 * the e copies reload into r0-r3 each time, ours keeps one r4 copy). Global order: t (46, 36 refs, prio 1.27) is
 * allocated long before the table (289, 17 refs, 0.34) and i (43, 0.76); the ROM needs i, table, t. Dropping the
 * 9-level nest on t's post-search set: 208; the nest on the loop inits (table refs 33, 0.83, still below t): 206-212.
 * Round 19 (unchanged, 168): cause of the t r3 / table r4 swap found: zb (u8 zero) is local-allocated into r4 (it is
 * born while the table is live, but local-alloc does not see global pseudos), so t cannot take r4 and goes to r3;
 * reload later evicts zb into sb. asm("" ::: "r3") after the t set gives the table r3 but t r6 (r4 still zb); making zb
 * global (asm "g" use after the L1 label or at the end) gives zb sb before the symbol address (288, 0.016) and x (32,
 * 0.016): x is spilled (zb needs prio < 0.016, impossible with 4 refs). Dummy "=l" locals around zb's birth / the
 * type*36 computation, zb set just before the t set, an explicit off = type * 36: 168-224. In the ROM the type*36
 * temp is computed in r4 (lsls/adds chain in r4) so t inherits r4 and zb avoids it; ours computes it in r0.
 */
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
    u32 z;
    u8 zb;

    if (type > 0x12)
        goto fail;
    for (slot = 0; slot < 5 && gUnk_03000330[slot].x58 != 0; slot++)
        ;
    if (anim == -1) {
        do { t = gUnk_08707E30; } while (0);
        for (i = 0; i < 19; i++, t++) {
            if (t->x04 == type) {
                type = i;
                anim = gUnk_08707E30[type].x08;
                break;
            }
        }
    } else {
        do { t = gUnk_08707E30; } while (0);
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
    do { e->x59 = 1; } while (0);
    z = 0; asm("" : "+r"(z));
    zb = 0; asm("" : "+r"(zb));
    do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { e->x5A = z; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
    do { do { do { do { do { do { do { do { do { t = &gUnk_08707E30[type]; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
    do { do { do { a = &t->x00[anim]; } while (0); } while (0); } while (0);
    e->x2D = slot;
    do { e->x00 = type; } while (0);
    do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { e->x04 = anim; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
    do { e->x06 = t->x0A; } while (0);
    e->x18 = x << 8;
    e->x1C = y << 8;
    asm("" :: "r"(z));
    e->x10 = e->x20 = x << 8;
    e->x14 = e->x24 = y << 8;
    do { do { do { e->oam = *a->x08; } while (0); } while (0); } while (0);
    e->oam.paletteNum = t->x06;
    asm("" :: "r"(type));
    e->oam.x = e->x18 >> 8;
    e->oam.y = e->x1C >> 8;
    e->x4C = a->x04;
    e->x54 = a->x0C;
    e->x50 = (u32)a->x08;
    e->x48 = a->x00;
    e->x38 = z;
    e->x3C = z;
    e->x0C = zb;
    e->x02 = zb;
    e->x08 = z;
    asm("" :: "X"(&&L1)); L1: asm("" :: "g"(z));
    sub_08041B28(e);
    gUnk_03000334++;
    asm("" :: "r"(type));
    return slot;
}
