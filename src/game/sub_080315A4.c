#include "global.h"

struct Pal {
    u16 x00[8];
    u16 x10[3];
    u16 x16[3];
    s32 x1C;
};

struct H {
    struct Pal pal[3];
    s32 x60;
    s32 x64;
    s16 x68;
    s16 x6A;
    u32 *x6C;
};

extern struct H gUnk_03000210;
extern u8 gUnk_030009EC;

void sub_080311FC(u32 *e, s32 mode);
void sub_080314D8(s32 id);

void sub_080315A4(void)
{
    s32 i;
    s32 id;
    if (gUnk_03000210.x6C == NULL)
        return;
    if (gUnk_03000210.x64 > 0) {
        gUnk_03000210.x64--;
        if (gUnk_03000210.x64 != gUnk_03000210.pal[gUnk_03000210.x6A].x1C >> 1)
            return;
        id = gUnk_03000210.x6A;
        if (id < 0)
            id = gUnk_03000210.x68;
        for (i = 0; i < gUnk_03000210.x60; i++) {
            u32 *e = &gUnk_03000210.x6C[i];
            if ((*e >> 28) == id)
                sub_080311FC(e, 1);
        }
    } else {
        id = gUnk_03000210.x68;
        for (i = 0; i < gUnk_03000210.x60; i++) {
            u32 *e = &gUnk_03000210.x6C[i];
            if (id < 0 || (*e >> 28) == id)
                sub_080311FC(e, 0);
        }
        gUnk_03000210.x68 = gUnk_03000210.x6A;
        gUnk_03000210.x6A++;
        if (gUnk_03000210.x6A > 2)
            gUnk_03000210.x6A = 0;
        gUnk_03000210.x64 = gUnk_03000210.pal[gUnk_03000210.x68].x1C;
        if (gUnk_03000210.x64 == 0)
            gUnk_03000210.x64 = 0x3C;
        sub_080314D8(gUnk_03000210.x68);
    }
    gUnk_030009EC = 1;
}
