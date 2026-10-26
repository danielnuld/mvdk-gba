#include "player.h"

struct Unk84 {
    u8 pad_00[0xC];
    u32 x0C;
};

struct Unk34 {
    u8 pad_00[0x34];
    s8 x34;
    u8 pad_35[0x4F];
    struct Unk84 *x84;
};

extern struct Unk34 *gUnk_030019AC;
extern struct Unk34 *gUnk_03001C78;
extern u16 gUnk_030006AC;

void sub_08061F24(void);

u32 sub_08062280(struct Player *o)
{
    struct Player *p = o;

    if ((gUnk_030019AC->x34 != 0 && !(gUnk_030019AC->x84->x0C & 0x1000000)) || gUnk_03001C78->x34 != 0) {
        ((void (*)(struct Player *))(*(u32 **)&p->xA0)[0x34 / 4])(o);
        sub_08061F24();
        if (gUnk_030006AC != 0)
            gUnk_030006AC--;
    }
    return;
}
