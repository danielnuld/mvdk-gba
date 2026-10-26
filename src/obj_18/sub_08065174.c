#include "player.h"

struct Mario {
    u8 pad_00[0x3A];
    u8 x3A;
    u8 pad_3B[4];
    u8 x3F;
};

extern struct Mario *gUnk_030006E0;
extern const u8 gUnk_08664610[];
extern const u8 gUnk_086647BC[];

u32 sub_080410B4(s32 slot, u32 id, u32 vol);
void sub_0804138C(u32 type, u32 dir, u32 x, u32 y);
void sub_0804A748(void *box, struct Player *o, u32 anim, u8 dir, u8 x3f, const u8 *tab);

void sub_08065174(struct Player *o)
{
    u32 r;
    s32 d;

    if (o->x54 == 5)
        o->x5C = 0;
    if (((o->x5C & 0xF0) >> 4) & 4) {
        sub_080410B4(o->x3D, 0xBA, 0);
        if (o->y == 0x7800) {
            d = o->x >> 11;
            if (d <= 3) {
                r = 1;
                goto draw;
            }
            if (d > 0x18) {
                r = 0;
                goto draw;
            }
        }
        if (o->y == 0xA800) {
            d = o->x >> 11;
            if (d <= 0xE) {
                r = 1;
                goto draw;
            }
            if (d > 0xF) {
                r = 0;
                goto draw;
            }
        }
        r = gUnk_08664610[gUnk_030006E0->x3A];
        gUnk_030006E0->x3A++;
        if (gUnk_030006E0->x3A == 10)
            gUnk_030006E0->x3A = 0;
draw:
        sub_0804138C(9, 0, (u16)(o->x >> 8), (u16)(o->y >> 8));
        sub_0804A748((u8 *)gUnk_030006E0 + 0x6C, o, 0, r, gUnk_030006E0->x3F, gUnk_086647BC);
    }
}
