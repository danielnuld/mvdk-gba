#include "player.h"

extern u8 gUnk_03000480;
extern u8 gUnk_08661EB8[];
extern s16 gUnk_030012E4;
extern u8 gUnk_03000437;

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);
void sub_08039B64(u8 index);
u8 sub_0805AD54(struct Player *o);
u8 sub_0805B09C(struct Player *o);

void sub_0805ACC0(struct Player *o)
{
    s32 py;

    if (!sub_0805AD54(o)) {
        if (o->x54 > 0x257) {
            sub_0804A644(o, 0x11, o->x40, gUnk_03000480, gUnk_08661EB8);
            o->x -= 0x800;
            o->y -= 0x800;
        }
        if (!sub_0805B09C(o)) {
            py = o->y >> 8;
            if (py >= gUnk_030012E4 || py < 0) {
                sub_08039B64(o->x3D);
                gUnk_03000437--;
            }
        }
    }
}
