#include "player.h"

extern u8 gUnk_030003AD;
extern u8 gUnk_080B77F4[];

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);
u8 sub_080527DC(struct Player *p);
u8 sub_08052A64(struct Player *p);

extern s16 gUnk_030012E4;
extern u32 gUnk_03001A1C;
extern u32 gUnk_030019A0;

void sub_080410B4(s32 slot, s32 sound, s32 c);

void sub_08053660(struct Player *p)
{
    if ((((p->x5C & 0xF0) >> 4) & 4) || (p->y >> 8) >= gUnk_030012E4) {
        p->x5C &= ~0xFF;
        p->x4C = -1;
        sub_080410B4(p->x3D, 5, 0);
        sub_0804A644(p, 0x3A, p->x40, gUnk_030003AD, gUnk_080B77F4);
        gUnk_03001A1C |= 0x02010800;
        gUnk_030019A0 |= 0x20000000;
    }
}
