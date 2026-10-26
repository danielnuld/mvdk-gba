#include "global.h"
struct Ent { u8 pad[3]; u8 x3; };
struct Rec { u16 n; u8 x2; u8 x3; u8 pad[4]; struct Ent e[1]; };
struct Item { u32 x0; u32 x4; u8 x8; u8 x9; u16 xA; struct Rec *xC; };
extern struct Item *gUnk_03000098;
extern s32 gUnk_0300009C;
extern u8 gUnk_03000BDC;
extern u8 gUnk_03000D3C;
void sub_0801B310(void)
{
    s32 i;
    struct Item *it;
    
    for (i = 0; i < gUnk_0300009C; i++) {
        it = &gUnk_03000098[i];
        if (gUnk_03000BDC) break;
        if (it->xA == 0) {
            if (it->x8 < it->xC->n - 1) {
                it->x8++;
            } else if (it->xC->x3 & 0x80) {
                it->x8 = 0;
            } else if (gUnk_03000D3C == 1 && gUnk_03000098[i].xC->x2 == 0x28) {
                gUnk_03000D3C = 2;
            }
            it->xA = it->xC->e[it->x8].x3;
        } else {
            it->xA = it->xA - 1;
        }
        it->xA = it->xA;
    }
}
