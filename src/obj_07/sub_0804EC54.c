#include "player.h"

struct AnimEntry;

void sub_0804A644(struct Player *p, s16 anim, u8 flip, u8 palette, const struct AnimEntry *table);
u8 sub_0804E178(struct Player *p, s32 dist);

extern u8 gUnk_03000386;
extern const struct AnimEntry gUnk_080B5F80[];
extern struct Player *gUnk_030019AC;
extern s32 gUnk_03001BA4;
extern s32 gUnk_03001B88;

#define ABSDIFF(a, b) ((a) - (b) >= 0 ? (a) - (b) : (b) - (a))

u8 sub_0804EC54(struct Player *p)
{
    if (ABSDIFF(gUnk_03001BA4, gUnk_030019AC->x >> 8) <= 0x27 && !sub_0804E178(p, 0x1000)
        && ABSDIFF((p->y >> 8) - gUnk_03001B88, 0x10) <= 0 && ABSDIFF(p->x >> 8, gUnk_03001BA4) <= 0x57) {
        if ((p->x >> 8) < gUnk_03001BA4)
            sub_0804A644(p, 0x25, 1, gUnk_03000386, gUnk_080B5F80);
        else
            sub_0804A644(p, 0x25, 0, gUnk_03000386, gUnk_080B5F80);
        return 1;
    }
    return 0;
}
