#include "player.h"

struct AnimFrame {
    u8 x00;
    u8 x01;
    u8 pad02[6];
    u32 x08;
    u8 pad0C[0xC];
    s8 x18;
    u8 x19;
    u16 x1A;
    u16 x1C;
    u16 x1E;
    u16 x20;
    u8 pad22[2];
};

extern struct OamData gUnk_03000EA0[];

/* Applies the frame's offset and affine matrix to OAM entry idx; *affine indexes the u16 OAM words of the next free
 * matrix (its params are the 4th word of each of 4 entries). The two branches are the same code (affine vs.
 * double-size); jump2's cross-jumping merges their vFlip tails into one copy, as in the ROM. */
void sub_0803D64C(struct Player *p, u16 *affine, u16 idx)
{
    struct AnimFrame *frame = &((struct AnimFrame *)p->x88)[p->x02];
    struct OamData *oam;

    if (frame->x08 & 0x10) {
        struct OamData *base = gUnk_03000EA0;
        oam = &base[idx];
        oam->x += frame->x18;
        oam->y += frame->x19;
        oam->matrixNum = *affine >> 4;
        oam->affineMode = 1;
        if (!oam->hFlip) {
            ((u16 *)base)[*affine + 3] = frame->x1A;
            ((u16 *)base)[*affine + 7] = frame->x1C;
        } else {
            oam->hFlip = 0;
            ((u16 *)base)[*affine + 3] = -frame->x1A;
            ((u16 *)base)[*affine + 7] = -frame->x1C;
        }
        if (!gUnk_03000EA0[idx].vFlip) {
            ((u16 *)base)[*affine + 11] = frame->x1E;
            ((u16 *)base)[*affine + 15] = frame->x20;
        } else {
            gUnk_03000EA0[idx].vFlip = 0;
            ((u16 *)base)[*affine + 11] = -frame->x1E;
            ((u16 *)base)[*affine + 15] = -frame->x20;
        }
        *affine += 16;
    } else if (frame->x08 & 0x20) {
        struct OamData *base = gUnk_03000EA0;
        oam = &base[idx];
        oam->x += frame->x18;
        oam->y += frame->x19;
        oam->matrixNum = *affine >> 4;
        oam->affineMode = 3;
        if (!oam->hFlip) {
            ((u16 *)base)[*affine + 3] = frame->x1A;
            ((u16 *)base)[*affine + 7] = frame->x1C;
        } else {
            oam->hFlip = 0;
            ((u16 *)base)[*affine + 3] = -frame->x1A;
            ((u16 *)base)[*affine + 7] = -frame->x1C;
        }
        if (!gUnk_03000EA0[idx].vFlip) {
            ((u16 *)base)[*affine + 11] = frame->x1E;
            ((u16 *)base)[*affine + 15] = frame->x20;
        } else {
            gUnk_03000EA0[idx].vFlip = 0;
            ((u16 *)base)[*affine + 11] = -frame->x1E;
            ((u16 *)base)[*affine + 15] = -frame->x20;
        }
        *affine += 16;
    }
}
