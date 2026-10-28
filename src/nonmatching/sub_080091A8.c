/* Round 18 (unchanged, 792): not worked beyond reading; sibling sub_0800ED18 now matches (src/game): same DMA
 * macro shape (src stored first, per-macro dma pointer, ctrl set at its first use, a function-scope `u8 *v6 =
 * gUnk_06010000` with asm("" :: "g"(v6)) at the end so it is reloaded from the pool per use, `b1 += (k = 0x200)`
 * with one asm "g" use so the constant pseudo takes r5 and is spilled/rematerialised). Here the ROM's ctl
 * 0x84000000 is a non-constant spilled pseudo set at the 2nd DMA (str r4, [sp]) with 0x20 = ctl + 0x20 (adds, cse
 * related-constant), 8 / 0x58 = ctl | k (orrs), 0x80 / 0x10 pool constants: try ctl = 0x84000000 with asm "+r"
 * only at the 2nd DMA (first DMA a literal 0x84000080) and the ED18 recipe. */
/* Round 17 (unchanged, 792; normalised 1114): ROM shape per step: dma[0] = src stored first (pool load), then
 * dst = *b + 0x06010000 (the symbol reloaded from the pool at most uses but kept in r3 across the 0x40/0x20 pair),
 * the count, the dma[2] read, *b = b0 + cumulative constant (b0 = the first *b read, r2), field = (u16)(n + K).
 * The dma base 0x040000D4 is loaded at the first DMA and kept in r7; 0x84000000 is a spilled pseudo at [sp]
 * (frame sub sp, #4) materialised with movs/lsls at the 2nd DMA: counts 0x20 are ctl + 0x20 (adds, the result in
 * r4 reused by the next 0x80-size DMA), 8 and 0x58 are ctl | k (movs k; ldr [sp]; orrs), 0x80 and 0x10 are pool
 * constants. Tried this round: the DMA as a macro with a macro-local or function-scope dma pointer, a function-scope
 * `u32 ctl = 0x84000000` with `ctl | (size >> 2)` or `ctl + ...` (gives the sub sp, #4 spill and src-first stores
 * but every count then goes through ctl with orrs), the VRAM symbol per use through
 * `({ u8 *p_ = gUnk_06010000; asm volatile("" : "+r"(p_)); p_; })` (reloaded per use as the ROM, but r6/r7
 * swap and the whole allocation shifts), `*b + sym` order: 866-1070 raw / 906-1184 normalised, all worse than
 * the inline-function draft. Next: find a form where only the 0x20/8/0x58 counts derive from a ctl variable. */
/* Tried: the DMA as a macro (dma[0] = src stored before dst is computed, as the ROM orders it) fixes those stores
 * but then 0x06010000 is CSE'd into one register (the ROM reloads it from the pool every time); net worse. */
/* NONMATCHING: logic complete; the ROM keeps 0x84000000 in a spilled pseudo and builds the 0x84000008/0x84000058 counts with orrs (and loads each DMA source before the 0x040000D4 base), which shifts the register allocation of the whole function (~792 diff lines) */
#include "global.h"

struct Unk03000A10 {
    u8 pad00[0x14];
    u32 x14;
    u32 x18;
    u32 x1C;
    u32 x20;
    u32 x24;
    u32 x28;
    u32 x2C;
    u8 x30;
    u8 pad31;
    u8 x32;
    u8 x33;
    u8 pad34[5];
    u8 x39;
    u8 pad3A[0xA];
    u8 x44;
    u8 pad45[3];
    u32 x48;
    u32 x4C;
    u32 x50;
    u8 pad54[8];
    u32 x5C;
    u8 x60;
    u8 x61;
    u8 x62;
    u8 x63[6];
    u8 x69[6];
    u8 x6F[6];
    u8 x75[6];
    u8 pad7B[3];
    u8 x7E;
    u8 x7F;
    u16 x80;
    u8 pad82[0x1A];
    u32 x9C[6];
    u16 xB4;
    u8 xB6;
    u8 xB7;
    u8 xB8;
    u8 xB9;
    u8 xBA;
    u8 xBB;
    u8 xBC;
    u8 xBD;
    u8 xBE;
    u8 padBF[0xD];
    u8 xCC;
    u8 padCD;
    u8 xCE;
    u8 xCF;
    u16 xD0;
    u16 xD2;
    u8 xD4;
    u8 xD5;
    u8 xD6;
    u8 xD7;
    u8 xD8;
    u8 padD9[3];
    u32 xDC;
    const u8 *xE0;
    u32 xE4[15];
    u8 pad120[3];
    u8 x123;
    u8 x124;
};

struct Unk03000B90 {
    u8 pad[0x20];
    u32 x20;
};

extern struct Unk03000A10 gUnk_03000A10;
extern struct Unk03000B90 gUnk_03000B90;
extern u8 gUnk_06010000[];
extern s8 gUnk_03000B80;
extern u32 gUnk_03001938;
extern const u8 gUnk_082EBC34[];
extern const u8 gUnk_082EAE80[];
extern const u8 gUnk_082F0BE4[];
extern const u8 gUnk_082E84DC[];
extern const u8 gUnk_082E8A58[];
extern const u8 gUnk_082F0CFC[];
extern const u8 gUnk_082F0C90[];
extern const u8 gUnk_082EFC70[];
extern const u8 gUnk_082EFCBC[];
extern const u8 gUnk_082F0770[];
extern const u8 gUnk_082F07BC[];
extern const u8 gUnk_082F0808[];
extern const u8 gUnk_082F0854[];
extern const u8 gUnk_082EFDB4[];
extern const u8 gUnk_082EFE00[];
extern const u8 gUnk_082EFE4C[];
extern const u8 gUnk_082EFE98[];
extern const u8 gUnk_082EE194[];
extern const u8 gUnk_082EFC04[];
extern const u8 gUnk_082F01B8[];
extern const u8 gUnk_082F0344[];
extern const u8 gUnk_082F094C[];
extern const u8 gUnk_082EB118[];
extern const u8 gUnk_08514014[];
extern const u8 gUnk_082F8F0C[];
extern const u8 gUnk_082EC2E0[];
extern const u8 gUnk_082E8EA8[];
extern const u8 gUnk_082E92C8[];

static inline void DmaCopy32(const void *src, void *dst, u32 size)
{
    volatile u32 *dma = (volatile u32 *)0x040000D4;
    dma[0] = (u32)src;
    dma[1] = (u32)dst;
    dma[2] = 0x84000000 | (size >> 2);
    dma[2];
}
#define LOAD(src, size) DmaCopy32(src, gUnk_06010000 + *b, size)
#define STEP(src, ctrl, bsz, field, aoff) \
    LOAD(src, ctrl);                      \
    *b += (bsz);                          \
    gUnk_03000A10.field = (u16)(n + (aoff))

void sub_080091A8(u16 *a, u16 *b)
{
    u16 n;
    u16 i;

    gUnk_03000A10.x30 = 1;
    gUnk_03000A10.xB6 = 0;
    gUnk_03000A10.x39 = 0;
    gUnk_03000A10.x44 = 0;
    gUnk_03000A10.x32 = 0;
    gUnk_03000A10.x33 = 1;
    gUnk_03000A10.xCC = 0;
    gUnk_03000A10.xD6 = 0;
    gUnk_03000A10.x14 = *a;
    LOAD(gUnk_082EBC34, 0x200);
    *b += 0x200;
    n = *a;
    gUnk_03000A10.x18 = (u16)(n + 0x10);
    STEP(gUnk_082EAE80, 0x80, 0x80, x24, 0x14);
    STEP(gUnk_082F0BE4, 0x80, 0x80, x28, 0x18);
    STEP(gUnk_082E84DC, 0x200, 0x200, x2C, 0x28);
    STEP(gUnk_082E8A58, 0x200, 0x200, x1C, 0x38);
    STEP(gUnk_082F0CFC, 0x80, 0x80, x20, 0x3C);
    STEP(gUnk_082F0C90, 0x40, 0x40, xE4[0], 0x3E);
    STEP(gUnk_082EFC70, 0x20, 0x20, xE4[1], 0x3F);
    STEP(gUnk_082EFCBC, 0x20, 0x20, xE4[2], 0x40);
    STEP(gUnk_082F0770, 0x20, 0x20, xE4[3], 0x41);
    STEP(gUnk_082F07BC, 0x20, 0x20, xE4[4], 0x42);
    STEP(gUnk_082F0808, 0x20, 0x20, xE4[5], 0x43);
    STEP(gUnk_082F0854, 0x20, 0x20, xE4[6], 0x44);
    STEP(gUnk_082EFDB4, 0x20, 0x20, xE4[7], 0x45);
    STEP(gUnk_082EFE00, 0x20, 0x20, xE4[8], 0x46);
    STEP(gUnk_082EFE4C, 0x20, 0x20, xE4[9], 0x47);
    STEP(gUnk_082EFE98, 0x20, 0x20, xE4[10], 0x48);
    STEP(gUnk_082EE194, 0x80, 0x80, xE4[11], 0x4C);
    STEP(gUnk_082EFC04, 0x40, 0x40, xE4[12], 0x4E);
    STEP(gUnk_082F01B8, 0x160, 0x160, xE4[13], 0x59);
    STEP(gUnk_082F0344, 0x20, 0x20, xE4[14], 0x5A);
    LOAD(gUnk_082F094C, 0x20);
    *b += 0x20;
    *a = n + 0x5B;
    gUnk_03000A10.x123 = 0;
    gUnk_03000A10.x124 = 0;
    gUnk_03000A10.xD7 = 3;
    gUnk_03000A10.xD8 = 0;
    gUnk_03000A10.xDC = 0;
    gUnk_03000A10.xE0 = gUnk_082EB118;
    if (gUnk_03000B80 == 4) {
        gUnk_03000A10.xCE = 0;
        gUnk_03000A10.xCF = 0;
        gUnk_03000A10.xD0 = 0;
        gUnk_03000A10.xD2 = 0;
        gUnk_03000A10.xD4 = 0;
        gUnk_03000A10.xD5 = 0;
    }
    if (!(gUnk_03000B90.x20 & 3)) {
        gUnk_03000A10.x48 = *a;
        if (gUnk_03000B90.x20 & 8) {
            LOAD(gUnk_08514014, 0x200);
            *b += 0x200;
            *a += 0x10;
        } else {
            LOAD(gUnk_082F8F0C, 0x200);
            *b += 0x200;
            *a += 0x10;
        }
    } else if (gUnk_03000B90.x20 & 1) {
        gUnk_03000A10.xB7 = 0;
        gUnk_03000A10.xB8 = 0;
        gUnk_03000A10.xB9 = 0;
        gUnk_03000A10.xBC = 0;
        gUnk_03000A10.xBA = 0;
        gUnk_03000A10.xBD = 0;
        gUnk_03000A10.xBB = 0;
        gUnk_03000A10.xBE = 0;
        gUnk_03000A10.x61 = 0;
        gUnk_03000A10.x60 = 6;
        for (i = 0; i < 6; i++) {
            gUnk_03000A10.x63[i] = 0;
            gUnk_03000A10.x69[i] = 0;
            gUnk_03000A10.x9C[i] = 0x101;
        }
        gUnk_03000A10.x4C = *a;
        LOAD(gUnk_082EC2E0, 0x300);
        *b += 0x300;
        *a += 0x18;
    } else if (gUnk_03000B90.x20 & 2) {
        gUnk_03000A10.x61 = 0;
        gUnk_03000A10.x62 = 0;
        gUnk_03000A10.x7F = 0;
        gUnk_03000A10.x7E = 0;
        gUnk_03000A10.x80 = 0;
        gUnk_03001938 &= ~0x20000;
        for (i = 0; i < 6; i++) {
            gUnk_03000A10.x63[i] = 0;
            gUnk_03000A10.x69[i] = 0;
            gUnk_03000A10.x6F[i] = 0;
            gUnk_03000A10.x75[i] = 0;
            gUnk_03000A10.x9C[i] = 0x101;
        }
        gUnk_03000A10.xB4 = 0;
        gUnk_03000A10.x4C = *a;
        LOAD(gUnk_082EC2E0, 0x300);
        *b += 0x300;
        n = *a;
        gUnk_03000A10.x50 = (u16)(n + 0x18);
        STEP(gUnk_082E8EA8, 0x200, 0x200, x5C, 0x28);
        LOAD(gUnk_082E92C8, 0x200);
        *b += 0x200;
        *a = n + 0x38;
    }
}
