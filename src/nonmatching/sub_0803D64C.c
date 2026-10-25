#include "player.h"

struct OamData {
    u32 y:8;
    u32 affineMode:2;
    u32 objMode:2;
    u32 mosaic:1;
    u32 bpp:1;
    u32 shape:2;
    u32 x:9;
    u32 matrixNum:3;
    u32 hFlip:1;
    u32 vFlip:1;
    u32 size:2;
    u16 tileNum:10;
    u16 priority:2;
    u16 paletteNum:4;
    u16 affineParam;
};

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

#define OAM_U16 ((u16 *)gUnk_03000EA0)

void sub_0803D64C(struct Player *p, u16 *affine, u16 idx)
{
    struct AnimFrame *frame = &((struct AnimFrame *)p->x88)[p->x02];
    struct OamData *oam;
    struct OamData *base;

    if (frame->x08 & 0x10) {
        base = gUnk_03000EA0;
        oam = &base[idx];
        oam->x += frame->x18;
        oam->y += frame->x19;
        oam->matrixNum = *affine >> 4;
        oam->affineMode = 1;
        if (!oam->hFlip) {
            ((u16 *)gUnk_03000EA0)[*affine + 3] = frame->x1A;
            ((u16 *)gUnk_03000EA0)[*affine + 7] = frame->x1C;
        } else {
            oam->hFlip = 0;
            ((u16 *)gUnk_03000EA0)[*affine + 3] = -frame->x1A;
            ((u16 *)gUnk_03000EA0)[*affine + 7] = -frame->x1C;
        }
    } else if (frame->x08 & 0x20) {
        base = gUnk_03000EA0;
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
    } else {
        return;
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
