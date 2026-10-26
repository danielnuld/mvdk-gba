#include "global.h"

struct Ent {
    s32 id;
    u8 x4;
    u8 x5;
    u8 pad6[0xA];
    s16 x10;
    u8 pad12[2];
};

struct Menu {
    u8 x0;
    u8 x1;
    u8 pad2[2];
    struct Ent ents[3];
    struct Ent items[1];
};

struct Gfx {
    u8 pad[0x108];
    u32 tab[1];
};

extern struct Gfx *gUnk_08078210;
extern u8 *gUnk_030000FC;

void sub_080064D4(u32 *pos, u32 gfx, u8 *dst, s32 n);
void sub_080065B4(u32 x, u32 y, u32 gfx, u8 *dst, s32 shift, s32 val);

#define GFX(id) (gUnk_08078210->tab[id])
#define DST (gUnk_030000FC + 0x920)

void sub_0802834C(struct Menu *m, s32 sel)
{
    s32 i;
    s32 n;
    u32 pos[2];
    u32 pos2[2];

    for (i = 0; i < m->x0; i++) {
        struct Ent *e = &m->ents[i];
        s32 id = e->id;
        s32 selected = 0;
        u32 x, y;
        if (i == sel)
            selected = 1;
        x = e->x4;
        y = e->x5;
        if (id != -1) {
            pos[0] = x;
            pos[1] = y;
            if (!selected)
                id += 0x19;
            sub_080064D4(pos, GFX(id), DST, 5);
        }
    }
    n = m->x1;
    if (m->ents[sel].x10 > 0)
        n = m->ents[sel].x10;
    for (i = 0; i < n; i++) {
        struct Ent *e = &m->items[i];
        s32 id = e->id;
        u32 x = e->x4;
        u32 y = e->x5;
        if (id != -1) {
            pos2[0] = x;
            pos2[1] = y;
            sub_080064D4(pos2, GFX(id), DST, 5);
        }
    }
    for (; i < m->x1; i++) {
        struct Ent *e = &m->items[i];
        u32 g = GFX(e->id);
        sub_080065B4(e->x4, e->x5, g, DST, 5, 0);
    }
}
