#include "player.h"

struct Unk030006E4 {
    u8 pad00[4];
    struct Player *x04;
    u8 pad08[8];
    u8 x10;
    u8 pad11[7];
    u8 x18[1];
};

extern struct Unk030006E4 *gUnk_030006E4;
extern struct Player *gUnk_030019AC;
extern u32 gUnk_03001A1C;
extern u32 gUnk_03001938;
extern u8 gUnk_03001B98;
extern u8 gUnk_086691BC[];

void sub_0804A748(u8 *list, struct Player *p, s16 a, u8 b, u8 c, u8 *e);
void sub_080720AC(void);
void sub_0807204C(u32 a, u32 b, u32 c);
u8 sub_08038DF4(u32, u32, u32, u32, u32, u32);

void sub_0806A488(struct Player *o)
{
    sub_0804A748(gUnk_030006E4->x18, o, 1, o->x40, gUnk_030006E4->x10, gUnk_086691BC);
    gUnk_03001A1C |= 0x2000;
    gUnk_030006E4->x04->y = o->y + 0x3000;
    gUnk_030019AC->x = -0x1000;
    gUnk_03001938 |= 0x400;
    gUnk_03001A1C |= 0x800000;
    sub_080720AC();
    if (gUnk_03001B98 != 0) {
        sub_0807204C(0x40, 0x80, 0);
    } else {
        sub_08038DF4(0xFF, 0x27, 0, 0x2C, 0x90, 0);
        sub_08038DF4(0xFF, 0x27, 0, 0x34, 0x90, 0);
        sub_08038DF4(0xFF, 0x27, 0, 0x3C, 0x90, 0);
        sub_08038DF4(0xFF, 0x27, 0, 0xC4, 0x90, 0);
        sub_08038DF4(0xFF, 0x27, 0, 0xBC, 0x90, 0);
        sub_08038DF4(0xFF, 0x27, 0, 0xB4, 0x90, 0);
        sub_0807204C(0x3C, 0x80, 0);
    }
}
