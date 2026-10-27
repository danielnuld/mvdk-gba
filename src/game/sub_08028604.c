#include "global.h"

struct Spr {
    u16 w;
};

struct Gfx {
    u8 pad[0x108];
    struct Spr *tab[1];
};

struct G {
    u8 pad0[0x120];
    u8 x120[0x800];
    u8 x920[0x800];
    u8 pad1120[4];
    s32 x1124;
    u8 pad1128[8];
    s16 x1130;
    s16 x1132;
    u8 pad1134[4];
    s16 x1138;
};

extern struct G *gUnk_030000FC;
extern struct Gfx *gUnk_08078210;
extern const s32 gUnk_08079D20[];

void sub_080064D4(u32 *pos, struct Spr *spr, u8 *dst, s32 n);

#define GFX(id) (gUnk_08078210->tab[id])

static inline void digits(u32 px, u32 py, s32 n)
{
    u32 pos[2];
    s32 k;
    k = 5; pos[0] = px; pos[1] = py;
    do {
        struct Spr *spr; s32 d = k + n % 10; spr = GFX(d);
        pos[0] -= spr->w;
        sub_080064D4(pos, spr, gUnk_030000FC->x120, 5);
        n /= 10;
    } while (n > 0);
}

void sub_08028604(void)
{
    struct G *g;
    s32 id;
    s32 sel;
    u32 pos[2];

    id = gUnk_08079D20[gUnk_030000FC->x1138];
    g = gUnk_030000FC;
    sel = 0;
    if (g->x1124 == 0)
        sel = 1;
    if (id != -1) {
        pos[0] = 0x12;
        pos[1] = 5;
        if (!sel)
            id += 0x19;
        sub_080064D4(pos, GFX(id), g->x920, 5);
    }
    digits(0x17, 9, gUnk_030000FC->x1130); digits(0x17, 0xd, gUnk_030000FC->x1132);
}
