#include "player.h"

struct AnimEntry {
    u8 pad_00[0x34];
    void (*x34)(struct Player *);
};

extern struct Player *gUnk_030019AC;
extern struct Player *gUnk_03001C78;
extern u32 gUnk_03001A1C;
extern u16 gUnk_0300042C;
extern u8 gUnk_0300042F;
extern u8 gUnk_08660EA8[];

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

u32 sub_08059AD0(struct Player *o)
{
    struct Player *q = o;

    if (((s8)gUnk_030019AC->x34 != 0 && !(((u32 *)gUnk_030019AC->x84)[3] & 0x1000000))
        || (s8)gUnk_03001C78->x34 != 0) {
        if ((gUnk_03001A1C & 0x10000000) && o->x04 <= 9) {
            gUnk_0300042C = 0;
            sub_0804A644(o, 0x14, 0, gUnk_0300042F, gUnk_08660EA8);
            sub_08071990(0x4B, 8, 0x10, 0x40, 0, 0x80, 0);
        }
        ((struct AnimEntry *)q->xA0)->x34(o);
    }
}
