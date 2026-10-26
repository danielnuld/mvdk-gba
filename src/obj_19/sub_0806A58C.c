#include "player.h"

struct Unk030006E4 {
    u8 pad00[0x10];
    u8 x10;
    u8 pad11[7];
    u8 x18[1];
};

extern struct Unk030006E4 *gUnk_030006E4;
extern struct Player *gUnk_030019AC;
extern u8 gUnk_03001B98;
extern u8 gUnk_086691BC[];

void sub_0804A748(u8 *list, struct Player *p, s16 a, u8 b, u8 c, u8 *e);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

void sub_0806A58C(struct Player *o)
{
    if (gUnk_03001B98 != 0) {
        gUnk_030019AC->x = 0x6800;
        if (o->x54 <= 0x1A3)
            o->x54 = 0x1A4;
    }
    if (o->x54 == 0x1DE) {
        sub_08071990(0xB0, 8, 0x10, 0x40, 0, 0x80, 0);
    } else if (o->x54 > 0x1FD) {
        sub_08071990(0xB6, 8, 0x10, 0x40, 0, 0x80, 0);
        sub_0804A748(gUnk_030006E4->x18, o, 2, o->x40, gUnk_030006E4->x10, gUnk_086691BC);
    }
}
