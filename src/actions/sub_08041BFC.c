#include "player.h"

struct Action {
    u8 pad00[0x1C];
    u32 x1C;
    u8 pad20[0x8];
};

struct ActionList {
    u8 pad00[0x24];
    struct Action *x24;
};

struct Unk08041BFC_Obj {
    u8 pad00[0xC];
    u8 x0C;
    u8 pad0D[0x2D - 0xD];
    u8 x2D;
    u8 pad2E[0x48 - 0x2E];
    struct ActionList *x48;
};

struct Unk08041BFC_Owner {
    u8 pad00[0x59];
    u8 x59;
};

struct Unk03000330 {
    u8 pad00[0x58];
    u8 x58;
    u8 x59;
    u8 pad5A[2];
};

extern struct Unk03000330 *gUnk_03000330;
extern u8 gUnk_03000334;

void sub_08041C98(struct Unk08041BFC_Obj *o, struct Action *a, s16 anim);


u8 sub_08041BFC(struct Unk08041BFC_Owner *w, struct Unk08041BFC_Obj *o, s32 anim)
{
    struct ActionList *list = o->x48;
    s16 i = -1;

    if (o->x0C & 1) {
        i = 0;
        anim = ((u16 *)list->x24)[1];
    }
    if (i >= 0) {
        struct Action *a = &list->x24[i];

        sub_08041C98(o, a, anim);
        if (a->x1C & 0x10) {
            u8 n = o->x2D;

            if (n <= 4 && gUnk_03000330[n].x58 == 1) {
                gUnk_03000330[n].x58 = 0;
                gUnk_03000330[n].x59 = 0;
                gUnk_03000334--;
            }
        } else
            w->x59 = 1;
        return 1;
    }
    return 0;
}
