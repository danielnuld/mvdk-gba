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

void sub_080311FC(u32 *e, s32 mode);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

void sub_080314D8(s32 id)
{
    s32 flag = 0;
    s32 hit = 0;
    if (gUnk_03000210.x6C == NULL)
        return;
    if (id < 0) {
        id = gUnk_03000210.x68;
        flag = 1;
    }
    {
    s32 i;
    for (i = 0; i < gUnk_03000210.x60; i++) {
        u32 *e = &gUnk_03000210.x6C[i];
        if ((*e >> 28) == id) {
            sub_080311FC(e, 2);
            hit = 1;
        }
    }
    }
    if (hit)
        sub_08071990(0x93, 8, 0x10, 0x40, 0, 0x80, 0);
    if (flag) {
        s32 t = gUnk_03000210.x6A;
        s32 cur;
        if (gUnk_03000210.x64 > gUnk_03000210.pal[t].x1C >> 1)
            return;
        cur = t;
        if (gUnk_03000210.x6C == NULL)
            return;
        if (cur < 0)
            cur = gUnk_03000210.x68;
        {
        s32 i;
        for (i = 0; i < gUnk_03000210.x60; i++) {
            u32 *e = &gUnk_03000210.x6C[i];
            if ((*e >> 28) == cur)
                sub_080311FC(e, 1);
        }
        }
    }
}
