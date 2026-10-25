#include "player.h"

struct A748Entry {
    s32 x00;
    u8 pad[0x34];
};

extern u8 gUnk_03000386;
extern struct A748Entry gUnk_080B5F80[];
extern u32 gUnk_03001A1C;
extern s16 gUnk_03000378;

void sub_0804A644(struct Player *p, s16 a, u8 b, u8 c, struct A748Entry *e);
void sub_080410B4(s32 slot, s32 sound, s32 c);
void sub_0800A258(void);

void sub_0804F240(struct Player *p)
{
    sub_0804A644(p, 0x2E, p->x40, gUnk_03000386, gUnk_080B5F80);
    p->x -= 0x800;
    p->y -= 0x800;
    sub_080410B4(p->x3D, 0x44, 0);
    gUnk_03001A1C |= 0x2000000;
    sub_0800A258();
    p->x0F = 0;
    gUnk_03000378 = 0;
    gUnk_03001A1C |= 0x4000000;
}
