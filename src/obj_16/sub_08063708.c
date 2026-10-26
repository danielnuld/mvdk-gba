#include "player.h"

extern u8 gUnk_030019EC;
extern u16 gUnk_03001D4C;
extern u16 gUnk_030006DC;
extern u8 gUnk_030006B9;
extern u8 gUnk_08663C88[];

void sub_0804A644(struct Player *p, s32 anim, u8 flip, u8 palette, void *table);
u8 sub_08062D8C(struct Player *);
void sub_08063A30(struct Player *);

void sub_08063708(struct Player *o)
{
    if (sub_08062D8C(o))
        return;
    if (gUnk_030019EC == 0) {
        if (gUnk_03001D4C >= gUnk_030006DC) {
            gUnk_03001D4C = 0;
            sub_0804A644(o, 5, 0, gUnk_030006B9, gUnk_08663C88);
            return;
        }
    } else {
        if (gUnk_03001D4C >= gUnk_030006DC)
            goto call;
    }
    gUnk_03001D4C++;
call:
    sub_08063A30(o);
}