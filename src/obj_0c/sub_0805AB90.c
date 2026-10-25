#include "player.h"

extern u8 gUnk_03000480;
extern u8 gUnk_08661EB8[];
extern s16 gUnk_03001720;
extern u8 gUnk_03000437;

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);
void sub_08039B64(u8 index);
u8 sub_0805AD54(struct Player *o);
u8 sub_0805B038(struct Player *o);

void sub_0805AB90(struct Player *o)
{
    s32 px;

    if (!sub_0805AD54(o) && !sub_0805B038(o)) {
        if (o->x54 > 0x257) {
            sub_0804A644(o, 0x11, o->x40, gUnk_03000480, gUnk_08661EB8);
            o->x -= 0x800;
            o->y -= 0x800;
        }
        px = o->x >> 8;
        if (px < -0x10 || px > gUnk_03001720) {
            sub_08039B64(o->x3D);
            gUnk_03000437--;
        }
    }
}
