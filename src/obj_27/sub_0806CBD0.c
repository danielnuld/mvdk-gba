#include "obj20.h"

extern struct Tbl gUnk_08668D38;
extern struct Player *gUnk_030019AC;
void sub_08071E14(u32 a);

void sub_0806CBD0(struct Player *o)
{
    if (o->x54 > 0x30 && o->x < gUnk_030019AC->x) {
        struct World *w = gUnk_030006E4;
        sub_0804A748((u8 *)w + 0x18, o, 0xF, o->x40, w->x12, &gUnk_08668D38);
    } else if (o->x54 > 0x3F) {
        *((u8 *)gUnk_030006E4 + 0x1B1) = 1;
        sub_08071E14(0xF5);
        {
            struct World *w = gUnk_030006E4;
            sub_0804A748((u8 *)w + 0x18, o, 0xF, o->x40, w->x12, &gUnk_08668D38);
        }
    }
}
