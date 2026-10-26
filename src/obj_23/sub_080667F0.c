#include "gameworld.h"

extern const u8 gUnk_08664DE8[];
extern const u8 gUnk_08664E90[];
extern const u8 gUnk_08664F38[];

void sub_08039B64(u32 slot);
void sub_0804A748(struct WorldSub *w, struct Player *o, u32 a, u32 b, u32 c, const u8 *tbl);

void sub_080667F0(struct Player *o)
{
    if (o->x0C & 1) {
        if (o->x00 == 0x21) {
            if (o->x04 != 1) {
                sub_08039B64(o->x3D);
                return;
            }
            o->x -= 0x1000;
            o->y -= 0x2000;
            sub_0804A748(gUnk_030006E0->subs, o, 2, (u8)o->x40, gUnk_030006E0->x50, gUnk_08664DE8);
        } else if (o->x00 == 0x22) {
            if (o->x04 != 1) {
                sub_08039B64(o->x3D);
                return;
            }
            o->x -= 0x1000;
            o->y -= 0x2000;
            sub_0804A748(gUnk_030006E0->subs, o, 2, (u8)o->x40, gUnk_030006E0->x51, gUnk_08664E90);
        } else if (o->x00 == 0x23) {
            if (o->x04 != 1) {
                sub_08039B64(o->x3D);
                return;
            }
            o->x -= 0x1000;
            o->y -= 0x2000;
            sub_0804A748(gUnk_030006E0->subs, o, 2, (u8)o->x40, gUnk_030006E0->x52, gUnk_08664F38);
        }
        ((struct WorldSub *)o->x84)->x13 = 7;
    }
}
