#include "player.h"

struct Unk030006E4 {
    u8 pad00[4];
    struct Player *x04;
    u8 pad08[8];
    u8 x10;
    u8 pad11[7];
    u8 x18[1];
};

struct Unk03000B90 {
    u8 pad00[0x14];
    u32 x14;
    u32 x18;
    u8 pad1C;
    u8 x1D[1];
};

extern struct Unk030006E4 *gUnk_030006E4;
extern struct Player *gUnk_030019AC;
extern struct Unk03000B90 gUnk_03000B90;
extern u32 gUnk_03001A1C;
extern u32 gUnk_03001938;
extern u8 gUnk_086691BC[];

void sub_0804A748(u8 *list, struct Player *p, s16 a, u8 b, u8 c, u8 *e);
void sub_080720AC(void);
void sub_08071FA0(u32 a, u32 b, u32 c, u8 *d);

void sub_0806A63C(struct Player *o)
{
    gUnk_030006E4->x04->x32 = o->x32;
    if (gUnk_030006E4->x04->y <= 0xA000)
        gUnk_030019AC->y = gUnk_030006E4->x04->y - 0x2000;
    if (o->y <= 0x6000) {
        gUnk_030006E4->x04->x32 = o->x32 = 0;
        o->y = 0x6000;
        gUnk_030006E4->x04->y = 0x9000;
        gUnk_03001938 &= ~0x400;
        gUnk_03001A1C &= ~0x800000;
        sub_080720AC();
        sub_08071FA0(gUnk_03000B90.x14, gUnk_03000B90.x18, 1, gUnk_03000B90.x1D);
        sub_0804A748(gUnk_030006E4->x18, o, 3, o->x40, gUnk_030006E4->x10, gUnk_086691BC);
    }
}
