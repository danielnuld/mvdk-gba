/* NONMATCHING: 10 diff lines, registers only: desc goes to sl and the zero of 'p->x0F = 0' (an HImode pseudo set
 * at the x99 join, local-alloc'd) to sb; the ROM has them swapped (desc sb, zero sl). The subs[] offset (World2 had
 * subs at 0x14, the ROM's is 0x18) and the sibling forms (chained palette store, &subs[e->x00]) are fixed. With
 * 'u32 type' the allocation matches exactly but the entry lsls/lsrs #0x18 of type disappears; casts at the store
 * move the extension there. Tried: else-arm forms, slot types, statement forms, permuter 600 s. */
#include "gameworld.h"

struct World2 {
    u8 pad_00[8];
    struct Player *x08;
    struct Player *x0C;
    u8 pad_10[3];
    u8 x13;
    u8 pad_14[4];
    struct WorldSub subs[1];
};

extern struct World2 *gUnk_030006E4;
extern struct AnimEntry gUnk_08665968[];

void sub_08067C30(struct Player *);
void sub_0806C2F8(struct Player *);
void sub_0804A424(struct Player *p);

void sub_08067614(struct Player *o, struct Player *p, u8 type, u8 slot, struct Desc *desc)
{
    struct AnimEntry *e;

    o->xA4 = (u32)sub_08067C30;
    o->xA8 = (u32)sub_0806C2F8;
    p->y += -0x800;
    p->x00 = type;
    if (gUnk_030006E4->x08->x04 == 0x25 || gUnk_030006E4->x0C->x04 == 0x25) {
        p->x04 = 4;
        o->x99 = 1;
    } else {
        p->x04 = 0;
        o->x99 = 0;
    }
    p->x06 = 0xE;
    e = &gUnk_08665968[p->x04];
    o->xA0 = (u32)e;
    p->oam = *e->x08;
    gUnk_030006E4->x13 = p->oam.paletteNum = desc->x06;
    p->oam.x = p->x >> 8;
    p->oam.y = p->y >> 8;
    p->x0F = 0;
    p->x88 = e->x04;
    p->x94 = e->x0C;
    p->x8C = (u32)e->x08;
    p->x84 = (u32)&gUnk_030006E4->subs[e->x00];
    p->x03 = e->x15;
    p->x56 = e->x10;
    p->x58 = e->x14;
    p->x5A = e->x12;
    if (gUnk_030006E4->x08->x04 != 0x25 && gUnk_030006E4->x0C->x04 != 0x25)
        p->x0A = *(u8 *)((u8 *)gUnk_030006E4 + 0x113);
    gUnk_030006E4->subs[3].x00 = 0;
    gUnk_030006E4->subs[3].x01 = e->x16;
    gUnk_030006E4->subs[3].x02 = e->x17;
    gUnk_030006E4->subs[3].x10 = 0;
    gUnk_030006E4->subs[3].x08 = 0x100000;
    gUnk_030006E4->subs[3].x0C = 0x8000;
    gUnk_030006E4->subs[3].x13 = 0;
    gUnk_030006E4->subs[3].x11 = 0;
    gUnk_030006E4->subs[3].x12 = 2;
    gUnk_030006E4->subs[3].x20 = 0;
    p->hitbox = p->x64;
    sub_0804A424(p);
    p->x5C = 0x100000;
    p->x60 = 0x8000;
}
