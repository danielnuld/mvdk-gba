#include "player.h"

struct Ent {
    u32 x00;
    u16 x04;
    u16 x06;
};

struct Hdr {
    u32 x00;
    struct Ent *x04;
};

struct Res {
    u8 pad_00[0x13];
    u8 x13;
    u8 x14;
    u8 x15;
    u8 x16;
    u8 pad_17[0xFD];
    struct Hdr *x114;
    u8 pad_118;
    u8 x119;
};

extern struct Res *gUnk_030006E4;
extern u8 gUnk_08665968[];
extern struct Ent gUnk_086656FC[];

void sub_08039B64(u32 slot);
void sub_0804A748(void *r, struct Player *p, s32 id, s32 flip, s32 pal, void *table);

#define ANIM(r) \
    if (o->x04 == 0) \
        sub_0804A748((u8 *)(r) + 0x18, o, 4, 0, (r)->x13, gUnk_08665968); \
    else if (o->x04 == 1) \
        sub_0804A748((u8 *)(r) + 0x18, o, 5, 0, (r)->x14, gUnk_08665968); \
    else if (o->x04 == 2) \
        sub_0804A748((u8 *)(r) + 0x18, o, 6, 0, (r)->x15, gUnk_08665968); \
    else \
        sub_0804A748((u8 *)(r) + 0x18, o, 7, 0, (r)->x16, gUnk_08665968)

void sub_08067CB4(struct Player *o)
{
    o->x4C = -1;
    if (*(s8 *)&o->x0A < 0x20) {
        if (o->x54 < gUnk_030006E4->x114->x04[*(s8 *)&o->x0A].x04)
            return;
        if (gUnk_030006E4->x119) {
            sub_08039B64(o->x3D);
            return;
        }
        ANIM(gUnk_030006E4);
        gPlayer[o->x3D].x99 = 1;
    } else {
        struct Res *r;

        if (o->x54 < gUnk_086656FC[*(s8 *)&o->x0A - 0x20].x04)
            return;
        r = gUnk_030006E4;
        if (r->x119) {
            sub_08039B64(o->x3D);
            return;
        }
        ANIM(r);
        gPlayer[o->x3D].x99 = 1;
    }
}
