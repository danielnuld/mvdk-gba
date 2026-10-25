#include "player.h"

/* an animation frame (0x24 bytes): +8 flags (0x10 = affine, 0x20 = double-size affine), +18.. its OAM offset and
 * affine matrix */
struct EffFrame {
    u8 pad_00[8];
    u32 flags;
    u8 pad_0C[0xC];
    s8 dx;
    u8 dy;
    s16 pa;
    s16 pb;
    s16 pc;
    s16 pd;
    u8 pad_22[2];
};

struct Effect {
    u8 pad_00[2];
    u8 frame;  /* +02 */
    u8 pad_03[0x49];
    struct EffFrame *frames;  /* +4C */
};

/* the affine parameters interleaved in 4 OAM entries (16 u16s) */
struct OamMatrix {
    u16 pad_00[3];
    s16 pa;
    u16 pad_08[3];
    s16 pb;
    u16 pad_10[3];
    s16 pc;
    u16 pad_18[3];
    s16 pd;
};

extern struct OamData gUnk_03000EA0[];

#define MAT(i) ((struct OamMatrix *)&((u16 *)oam)[i])

/* makes shadow OAM entry `idx` affine with the current frame's matrix, put in the next free matrix slot
 * (*mat: a u16 index into the shadow OAM, 0x10 per matrix); flips are folded into the matrix */
void sub_08041978(struct Effect *e, u16 *mat, u16 idx)
{
    struct EffFrame *f = &e->frames[e->frame];

    if (f->flags & 0x10) {
        struct OamData *oam = gUnk_03000EA0;

        oam[idx].x += f->dx;
        oam[idx].y += f->dy;
        oam[idx].matrixNum = *mat >> 4;
        oam[idx].affineMode = 1;
        if (!oam[idx].hFlip) {
            MAT(*mat)->pa = f->pa;
            MAT(*mat)->pb = f->pb;
        } else {
            oam[idx].hFlip = 0;
            MAT(*mat)->pa = -f->pa;
            MAT(*mat)->pb = -f->pb;
        }
        if (!gUnk_03000EA0[idx].vFlip) {
            MAT(*mat)->pc = f->pc;
            MAT(*mat)->pd = f->pd;
        } else {
            gUnk_03000EA0[idx].vFlip = 0;
            MAT(*mat)->pc = -f->pc;
            MAT(*mat)->pd = -f->pd;
        }
        *mat += 0x10;
    } else if (f->flags & 0x20) {
        struct OamData *oam = gUnk_03000EA0;

        oam[idx].x += f->dx;
        oam[idx].y += f->dy;
        oam[idx].matrixNum = *mat >> 4;
        oam[idx].affineMode = 3;
        if (!oam[idx].hFlip) {
            MAT(*mat)->pa = f->pa;
            MAT(*mat)->pb = f->pb;
        } else {
            oam[idx].hFlip = 0;
            MAT(*mat)->pa = -f->pa;
            MAT(*mat)->pb = -f->pb;
        }
        if (!gUnk_03000EA0[idx].vFlip) {
            MAT(*mat)->pc = f->pc;
            MAT(*mat)->pd = f->pd;
        } else {
            gUnk_03000EA0[idx].vFlip = 0;
            MAT(*mat)->pc = -f->pc;
            MAT(*mat)->pd = -f->pd;
        }
        *mat += 0x10;
    }
}
