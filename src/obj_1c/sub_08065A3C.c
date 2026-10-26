#include "player.h"

struct Mario {
    u8 pad_00[0x40];
    u8 x40;
    u8 x41;
    u8 x42;
    u8 pad_43;
    struct Player *x44;
    struct Player *x48;
    struct Player *x4C;
    u8 x50;
    u8 x51;
    u8 x52;
};

extern struct Mario *gUnk_030006E0;
extern struct Player *gUnk_030019AC;
extern u32 gUnk_03001938;
extern const u8 gUnk_086648A8[];
extern const u8 gUnk_08664A68[];
extern const u8 gUnk_08664C28[];
extern const u8 gUnk_08664DE8[];
extern const u8 gUnk_08664E90[];
extern const u8 gUnk_08664F38[];

void sub_0804A748(void *box, struct Player *o, u32 anim, u8 dir, u8 x3f, const u8 *tab);
u32 sub_080410B4(s32 slot, u32 id, u32 vol);

void sub_08065A3C(struct Player *o)
{
    if (!(((u32 *)gUnk_030019AC->x84)[3] & 0x1000000) && o->y == gUnk_030019AC->y) {
        if (o->x - 0x400 <= gUnk_030019AC->x && o->x + 0x1300 >= gUnk_030019AC->x && (gUnk_030019AC->x5C & 0x2000000)
            && ((gPlayer[gUnk_030019AC->x48].x00 == 0x1D && o->x00 == 0x1A)
                || (gPlayer[gUnk_030019AC->x48].x00 == 0x1E && o->x00 == 0x1B)
                || (gPlayer[gUnk_030019AC->x48].x00 == 0x1F && o->x00 == 0x1C))) {
            if (o->x - 0x400 <= gUnk_030019AC->x && o->x + 0xC00 > gUnk_030019AC->x) {
                gUnk_030019AC->x = o->x + 0x400;
                gUnk_030019AC->x40 = 1;
            } else {
                gUnk_030019AC->x = o->x + 0x1200;
                gUnk_030019AC->x40 = 0;
            }
            if (gPlayer[gUnk_030019AC->x48].x00 == 0x1D && o->x00 == 0x1A) {
                sub_0804A748((u8 *)gUnk_030006E0 + 0x6C, o, 1, 0, gUnk_030006E0->x40, gUnk_086648A8);
                sub_080410B4(gUnk_030019AC->x3D, 0x97, 0);
                gUnk_03001938 |= 0x100;
                sub_0804A748((u8 *)gUnk_030006E0 + 0x6C, gUnk_030006E0->x44, 1, o->x40, gUnk_030006E0->x50,
                             gUnk_08664DE8);
            } else if (gPlayer[gUnk_030019AC->x48].x00 == 0x1E && o->x00 == 0x1B) {
                sub_0804A748((u8 *)gUnk_030006E0 + 0x6C, o, 1, 0, gUnk_030006E0->x41, gUnk_08664A68);
                sub_080410B4(gUnk_030019AC->x3D, 0x97, 0);
                gUnk_03001938 |= 0x100;
                sub_0804A748((u8 *)gUnk_030006E0 + 0x6C, gUnk_030006E0->x48, 1, o->x40, gUnk_030006E0->x51,
                             gUnk_08664E90);
            } else if (gPlayer[gUnk_030019AC->x48].x00 == 0x1F && o->x00 == 0x1C) {
                sub_0804A748((u8 *)gUnk_030006E0 + 0x6C, o, 1, 0, gUnk_030006E0->x42, gUnk_08664C28);
                sub_080410B4(gUnk_030019AC->x3D, 0x97, 0);
                gUnk_03001938 |= 0x100;
                sub_0804A748((u8 *)gUnk_030006E0 + 0x6C, gUnk_030006E0->x4C, 1, o->x40, gUnk_030006E0->x52,
                             gUnk_08664F38);
            }
        }
    }
}
