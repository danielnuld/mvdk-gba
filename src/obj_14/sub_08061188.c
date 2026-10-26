#include "player.h"

extern u8 gUnk_03001D40;
extern u8 gUnk_03001D3C;
extern u8 gUnk_03001D44;

void sub_0805FE24(struct Player *o);
void sub_0805FE90(struct Player *o);
void sub_0805FEFC(struct Player *o);

void sub_08061188(struct Player *o)
{
    if (o->x00 == 0xB2) {
        if (gUnk_03001D40 != 0 && o->x4C == 0)
            sub_0805FE24(o);
        gUnk_03001D40 = 0;
    }
    if (o->x00 == 0xB4) {
        if (gUnk_03001D3C != 0 && o->x4C == 0)
            sub_0805FE90(o);
        gUnk_03001D3C = 0;
    }
    if (o->x00 == 0xB6) {
        if (gUnk_03001D44 != 0 && o->x4C == 0)
            sub_0805FEFC(o);
        gUnk_03001D44 = 0;
    }
}
