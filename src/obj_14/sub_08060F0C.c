#include "player.h"

struct Row {
    u8 x00;
    u8 x01;
};

extern struct Row gUnk_0854301C;
extern u16 gUnk_030005F0;
extern u8 gUnk_030005E8;
extern u8 gUnk_030005E9;
extern struct Player *gUnk_03001D10[];
extern u8 gUnk_08662CA4[];

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

void sub_08060F0C(struct Player *o)
{
    gPlayer->x99 = 0;
    gUnk_030005F0 = gUnk_0854301C.x01;
    gUnk_030005E8 = 0;
    gUnk_03001D10[0]->x54 = 0x1E;
    sub_0804A644(o, 1, o->x40, gUnk_030005E9, gUnk_08662CA4);
    sub_08071990(0x4B, 8, 0x10, 0x40, 0, 0x80, 0);
}
