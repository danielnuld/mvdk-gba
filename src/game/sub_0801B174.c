#include "player.h"
struct Row { u8 pad[0x1A]; u16 x1A; u16 x1C; u16 x1E; u16 x20; u8 pad2[2]; };
struct Aff { u8 pad[0x16]; u16 x16; u8 pad2[6]; u16 x1E; };
extern s8 gUnk_0300008A;
extern s8 gUnk_03000084;
extern struct Row gUnk_085CD18C[];
extern struct OamData gUnk_03000EA0[];
#define A(j) ((struct Aff *)&((u16 *)o)[j])
void sub_0801B174(void)
{
    struct Row *t;
    u8 j;
    u16 n;
    struct OamData *o;
    t = &gUnk_085CD18C[gUnk_0300008A];
    j = 0;
    o = gUnk_03000EA0;
    if (gUnk_03000084 != 0) {
        n = gUnk_03000084;
        gUnk_03000EA0[n].matrixNum = 0;
        gUnk_03000EA0[n].affineMode = 3;
        if (!gUnk_03000EA0[n].hFlip) {
            gUnk_03000EA0[0].affineParam = t->x1A;
            gUnk_03000EA0[1].affineParam = t->x1C;
        } else {
            gUnk_03000EA0[n].hFlip = 0;
            gUnk_03000EA0[0].affineParam = -t->x1A;
            gUnk_03000EA0[1].affineParam = -t->x1C;
        }
        if (!gUnk_03000EA0[n].vFlip) {
            A(j)->x16 = t->x1E;
            A(j)->x1E = t->x20;
        } else {
            gUnk_03000EA0[n].vFlip = 0;
            A(j)->x16 = -t->x1E;
            A(j)->x1E = -t->x20;
        }
    }
}
