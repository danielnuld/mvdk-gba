/* NONMATCHING: one register pair. The 0x80 test after the second DMA: the ROM loads the flags into r1 and the constant into r0 (ldr r1, [r0, #8]; movs r0, #0x80; ands r0, r1); ours swaps them. Cause: regmove forward pass (regmove.c ~2569) ties the and output to operand 1 (the loaded value, it dies there) before trying the commutative operand 2; the ROM tied it to the constant, so in the ROM op 1 must have failed (e.g. REG_LIVE_LENGTH < 0: the flags value live across blocks) or been the constant. x declared in a block after sy fixed the old frames/x (r6/r7) swap. Tried: 0x80 & f, a flags local, a u32/s32/u8 mask local, (f != 0), (s8) test, frame pointer, bitfield, decl orders. Round 7: inlines tst(m, f) / ({ f; m = 0x80; m & f; }) with u32/s32 masks: the and is still tied to the load (the RTL keeps the load as operand 1); the permuter only cheats
 * Round 8: `m = 0x80; m = f & m;` (target = op 2, so expand swaps) hoists the mask out of the loop (154-182 lines, any scope/type); do { } while (0) around the load or the test and an f local in a block change the frame (82+); `== 0x80`, `!= 0`, `0x80 & (s32)f` same 4 lines.
 * Round 11: `((u8 *)&x08)[0]`, (s32)/(u8) casts, pointer-arith forms: same 4 or worse; an extra u32 argument to
 * sub_08041154 (flags kept live in r1) and `asm("" :: "r"(f))` after the test change the frame (148+).
 */
#include "player.h"

struct EffectFrame {
    u8 x00;  /* tile block */
    u8 x01;
    u8 x02;  /* x offset (px, signed) */
    u8 x03;  /* y offset (signed) */
    u8 pad_04[0x4];
    u32 x08; /* flags: 0x80 = affine (sub_08041154) */
    u8 pad_0C[0x18];
};

struct EffectSize {
    u8 x00;
    u8 x01;  /* width (px) */
    u8 x02;  /* height */
};

/* one of the 5 entries of the effect pool at gUnk_03000330 (0x5C bytes) */
struct Effect {
    u8 pad_00[0x2];
    u8 x02;  /* frame index */
    u8 pad_03[0x15];
    s32 x18; /* x, 8.8 */
    s32 x1C; /* y, 8.8 */
    u8 pad_20[0xF];
    s8 x2F;  /* facing: 0 = right */
    u8 pad_30[0x2];
    u16 x32; /* bytes of tiles per frame */
    u16 x34; /* tiles per frame */
    u16 x36; /* tile data stride */
    u8 pad_38[0x8];
    struct OamData x40;
    struct EffectSize *x48;
    struct EffectFrame *x4C;
    u8 pad_50[0x4];
    u32 x54; /* tile data */
    u8 x58;  /* in use */
    u8 x59;
    u8 pad_5A[0x2];
};

extern struct Effect *gUnk_03000330;
extern u8 gUnk_03000334;
extern s16 gUnk_03001724;
extern s16 gUnk_030012F4;
extern struct OamData gUnk_03000EA0[];

void sub_08041154(u16 oamIndex);
void sub_08041978(struct Effect *e, u32 a, u16 n);

#define DMA3_SET(src, dst, ctrl)                            \
    {                                                       \
        dma[0] = (u32)(src);                                \
        dma[1] = (u32)(dst);                                \
        dma[2] = (ctrl);                                    \
        dma[2];                                             \
    }

/* draws the effects on screen: OAM entry and tiles by DMA3, then sub_08041978 */
/* draws the effects of the pool: OAM entry (template x40) and the frame's tiles by DMA3, culled off screen; then
 * sub_08041978 for those with x59 (it is passed the first entry each time: e is not advanced in that loop) */
void sub_0804170C(u16 *oamIndex, u16 *tileNum, u16 *vramOffset, u32 a3)
{
    struct Effect *e = gUnk_03000330;
    volatile u32 *dma;
    s16 i;
    u16 n;

    if (gUnk_03000334 == 0)
        return;
    for (i = 0, dma = (volatile u32 *)0x040000D4; i <= 4; i++, e++) {
        if (e->x58) {
            struct Effect *q = e;
            u16 sx, sy;

            if (q->x2F == 0)
                sx = (q->x18 >> 8) - (s8)q->x4C[q->x02].x02 - gUnk_03001724;
            else
                sx = (q->x18 >> 8) + (s8)q->x4C[q->x02].x02 - gUnk_03001724;
            sy = (q->x1C >> 8) + (s8)q->x4C[q->x02].x03 - gUnk_030012F4;
            {
            s32 x = (s16)sx;
            if (x + q->x48->x01 >= 0 && x <= 0xEF
                && (s16)sy + q->x48->x02 >= 0 && (s16)sy <= 0x9F) {
                DMA3_SET(&q->x40, &gUnk_03000EA0[*oamIndex], 0x84000002);
                DMA3_SET(q->x54 + q->x4C[q->x02].x00 * q->x36 * 4, 0x06010000 + *vramOffset,
                         (q->x32 >> 2) | 0x84000000);
                if (q->x4C[q->x02].x08 & 0x80)
                    sub_08041154(*oamIndex);
                gUnk_03000EA0[*oamIndex].x = x;
                gUnk_03000EA0[*oamIndex].y = sy;
                gUnk_03000EA0[*oamIndex].tileNum += *tileNum;
                gUnk_03000EA0[*oamIndex].priority = 1;
                (*oamIndex)++;
                *tileNum += q->x34;
                *vramOffset += q->x32;
            }
            }
        }
    }
    n = 0;
    for (i = 0, e = gUnk_03000330; i <= 4; i++) {
        if (e->x58 && e->x59) {
            sub_08041978(e, a3, n);
            n++;
        }
    }
}
