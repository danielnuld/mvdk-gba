#include "global.h"

struct Ent {
    u8 x0;
    u8 x1;
    u8 x2;
    u8 x3;
};

extern s8 gUnk_03000082;
extern s8 gUnk_03000BD4;
extern u8 gUnk_03000BD8;
extern s8 gUnk_03000080;
extern struct Ent *gUnk_0300007C;

u16 sub_0801095C(u32, u32, u32);
void sub_08017BD0(u32, u32, u32, u32, u32);

void sub_080181BC(void)
{
    if (gUnk_03000082 == 2) {
        u8 i = gUnk_03000BD4 - 1;
        if (i <= 5) {
            u16 t = sub_0801095C(i, gUnk_03000BD8, 1);
            sub_08017BD0(0xAC, 0x8C, 6, t, gUnk_0300007C[gUnk_03000080].x1 >> 7);
        }
    } else if (gUnk_03000082 == 0) {
        if (gUnk_03000BD4 <= 5) {
            u16 t = sub_0801095C((u8)gUnk_03000BD4, gUnk_03000BD8, 0);
            sub_08017BD0(0xAC, 0x8C, 6, t, gUnk_0300007C[gUnk_03000080].x1 >> 7);
        }
    }
}
