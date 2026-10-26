#include "player.h"

extern u8 gUnk_03001D48;
extern s16 gUnk_030006D4;
extern u8 gUnk_030006B9;
extern u8 gUnk_08663C88[];

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_08063A30(struct Player *o)
{
    if (gUnk_03001D48 != 0 || gUnk_030006D4 != 0) {
        if (gUnk_030006D4 != 0)
            gUnk_030006D4--;
    } else {
        gUnk_030006D4 = 0x78;
        sub_0804A644(o, 7, 0, gUnk_030006B9, gUnk_08663C88);
    }
}
