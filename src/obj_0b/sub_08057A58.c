#include "player.h"

struct Ent {
    u8 type;
    u8 x01;
    u16 x02;
    u16 x04;
    u16 x06;
};

struct Slot {
    struct Ent *list;
    u32 x04;
};

extern u8 gUnk_030003CB;
extern struct Slot *gUnk_030003C4;
extern s16 gUnk_030003DC;
extern u16 gUnk_03001C44;
extern u16 gUnk_030003D0[];
extern u8 gUnk_030003CA;
extern u8 gUnk_03001C7C;
extern u8 gUnk_030003C9;
extern u8 gUnk_086604B8[];

u8 sub_08057E54(struct Player *o);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
u8 sub_08038DF4(u32, u32, u32, u32, u32, u32);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_08057A58(struct Player *o)
{
    struct Slot *s;
    u16 v;
    u8 i;
    s8 k;

    if (sub_08057E54(o) == 0) {
        if (o->x54 == 0x17)
            sub_08071990(0x8F, 8, 0x10, 0x40, 0, 0x80, 0);
        if (gUnk_030003CB != 0 && (o->x0C & 1)) {
            s = &gUnk_030003C4[gUnk_030003DC];
            v = o->x54;
            gUnk_030003CB = 0;
            if (*(s8 *)&o->x0A == 0 && s->list != 0) {
                for (i = 0; (s8)i < (s32)gUnk_03001C44;) {
                    gUnk_030003CA = i;
                    k = i;
                    gUnk_030003D0[k] = s->list[k].x02;
                    sub_08038DF4(0xFF, s->list[k].type, -1, s->list[k].x04, 0, 0);
                    i = k + 1;
                }
                o->x0A = 1;
            }
            gUnk_03001C7C = 0;
            sub_0804A644(o, 4, o->x40, gUnk_030003C9, gUnk_086604B8);
            o->x54 = v;
        }
    }
}
