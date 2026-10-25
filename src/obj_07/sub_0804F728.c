#include "player.h"

struct A748Entry {
    s32 x00;
    u8 pad[0x34];
};

extern u8 gUnk_03000386;
extern struct A748Entry gUnk_080B5F80[];

void sub_0804A644(struct Player *p, s16 a, u8 b, u8 c, struct A748Entry *e);
extern s16 gUnk_030012E4;
extern u32 gUnk_03001A1C;

void sub_080410B4(s32 slot, s32 sound, s32 c);
void sub_0800A258(void);

void sub_0804F728(struct Player *p)
{
    if (((p->x5C & 0xF0) >> 4) & 4 || p->y >> 8 >= gUnk_030012E4) {
        p->x5C &= ~0xFF;
        p->x4C = -1;
        sub_080410B4(p->x3D, 5, 0);
        sub_0804A644(p, 0x2F, p->x40, gUnk_03000386, gUnk_080B5F80);
        gUnk_03001A1C |= 0x2000000;
        sub_0800A258();
    }
}
