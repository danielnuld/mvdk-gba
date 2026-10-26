/* NONMATCHING: registers only: the ROM hoists the constant 9 and &gUnk_030000FC into r7/r8 after the loop guard; ours puts the constant in the loop */
#include "global.h"

struct Spr {
    u16 w;
};

struct Gfx {
    u8 pad[0x108];
    struct Spr *tab[1];
};

struct G {
    u8 pad0[0x920];
    u8 x920[0x800];
    u8 pad1120[4];
    s32 x1124;
    u8 pad1128[0xC];
    s16 x1134;
    s16 x1136;
    u8 pad1138[2];
    s16 x113A;
};

extern struct G *gUnk_030000FC;
extern struct Gfx *gUnk_08078210;
extern const s32 gUnk_08079D28[];

void sub_080064D4(u32 *pos, struct Spr *spr, u8 *dst, s32 n);
void sub_080281C8(void *a, u32 x, u32 y, u16 *idx, s32 flag);

#define GFX(id) (gUnk_08078210->tab[id])

void sub_08028824(u16 *idx)
{
    struct G *g;
    s32 id;
    s32 sel;
    s32 n;
    s32 x, y;
    u32 pos[2];
    u32 pos2[2];

    id = gUnk_08079D28[gUnk_030000FC->x1136];
    g = gUnk_030000FC;
    sel = 0;
    if (g->x1124 == 0)
        sel = 1;
    if (id != -1) {
        pos[0] = 0xC;
        pos[1] = 5;
        if (!sel)
            id += 0x19;
        sub_080064D4(pos, GFX(id), g->x920, 5);
    }
    n = gUnk_030000FC->x113A;
    x = n * 2 + 10;
    y = 9;
    for (; n <= 7; n++, x += 2) {
        s32 s2 = 0;
        if (gUnk_030000FC->x1124 == 1)
            s2 = 1;
        id = 0x18;
        pos2[0] = x;
        pos2[1] = y;
        if (!s2)
            id = 0x31;
        sub_080064D4(pos2, GFX(id), gUnk_030000FC->x920, 5);
    }
    if (gUnk_030000FC->x1124 == 1) {
        u32 px = gUnk_030000FC->x1134 * 16;
        sub_080281C8((u8 *)gUnk_030000FC + 0x3C, px + 0x48, 0x40, idx, 0);
    }
    sub_080281C8((u8 *)gUnk_030000FC + 0x64 + gUnk_030000FC->x1134 * 0x14, 0x58, 0x60, idx, 0);
}
