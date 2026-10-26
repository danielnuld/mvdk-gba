#include "player.h"

struct Mario {
    u8 pad_00[0x3A];
    u8 x3A;
    u8 pad_3B[3];
    u8 x3E;
    u8 pad_3F[0x61];
    u32 xA0;
    u8 pad_A4;
    u8 xA5;
    u8 xA6;
};

extern struct Mario *gUnk_030006E0;
extern s16 gUnk_030012E4;
extern u32 gUnk_030019A0;
extern const u8 gUnk_08664610[];
extern const u8 gUnk_08664698[];

u32 sub_080410B4(s32 slot, u32 id, u32 vol);
void sub_08039B64(u8 index);
void sub_0804A748(void *box, struct Player *o, u32 anim, u32 dir, u8 x3e, const u8 *tab);

void sub_08064D40(struct Player *o)
{
    if ((o->y >> 8) >= gUnk_030012E4) {
        sub_08039B64(o->x3D);
        return;
    }
    if (gUnk_030019A0 & 0x40000) {
        sub_0804A748((u8 *)gUnk_030006E0 + 0x6C, o, 2, gUnk_08664610[gUnk_030006E0->x3A], gUnk_030006E0->x3E,
                     gUnk_08664698);
        gUnk_030006E0->xA0 = 0x8000;
        gUnk_030006E0->xA5 = 2;
        gUnk_030006E0->xA6 = 2;
        o->x60 = 0x8000;
    } else {
        if (o->x54 == 5)
            o->x5C = 0;
        if (((o->x5C & 0xF0) >> 4) & 4) {
            sub_080410B4(o->x3D, 0xF3, 0);
            sub_0804A748((u8 *)gUnk_030006E0 + 0x6C, o, 0, gUnk_08664610[gUnk_030006E0->x3A], gUnk_030006E0->x3E,
                         gUnk_08664698);
            gUnk_030006E0->x3A++;
            if (gUnk_030006E0->x3A == 10)
                gUnk_030006E0->x3A = 0;
        }
    }
}
