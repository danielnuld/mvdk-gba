#include "gameworld.h"

extern const u8 gUnk_086641E8[];
extern const u8 gUnk_086648A8[];
extern const u8 gUnk_08664A68[];
extern const u8 gUnk_08664C28[];

void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_0804A748(struct WorldSub *w, struct Player *o, u32 a, u32 b, u32 c, const u8 *tbl);

void sub_080661D0(struct Player *o)
{
    if (o->x54 == 0x34) {
        sub_08071990(0x4A, 8, 0x10, 0x40, 0, 0x80, 0);
        sub_0804A748(gUnk_030006E0->subs, gUnk_030006E0->x08, 0x12, (u8)gUnk_030006E0->x08->x40,
                     gUnk_030006E0->x11, gUnk_086641E8);
    }
    if (o->x0C & 1) {
        if (o->x00 == 0x1A) {
            sub_0804A748(gUnk_030006E0->subs, o, 7, (u8)o->x40, gUnk_030006E0->x40, gUnk_086648A8);
        } else if (o->x00 == 0x1B) {
            sub_0804A748(gUnk_030006E0->subs, o, 7, (u8)o->x40, gUnk_030006E0->x41, gUnk_08664A68);
        } else if (o->x00 == 0x1C) {
            sub_0804A748(gUnk_030006E0->subs, o, 7, (u8)o->x40, gUnk_030006E0->x42, gUnk_08664C28);
        }
    }
}
