#include "player.h"

extern s16 gUnk_03000698;

u8 sub_08061AD0(struct Player *o);
void sub_08062574(struct Player *o);

void sub_08062358(struct Player *o)
{
    if (sub_08061AD0(o) == 0) {
        if (o->x54 >= gUnk_03000698)
            sub_08062574(o);
    }
}
