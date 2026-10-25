#include "player.h"

struct AnimEntry {
    u8 pad[0x34];
    void (*x34)(struct Player *);
};

struct ActList {
    u8 pad_00[0xC];
    u32 xC;
};

extern struct Player *gUnk_030019AC;
extern struct Player *gUnk_03001C78;
extern struct Player *gUnk_03001D10[];
extern u32 gUnk_03001A1C;

void sub_08061188(struct Player *);
void sub_08060B30(void);
void sub_0805FAE8(void);

u32 sub_08060E78(struct Player *o)
{
    u8 i;
    struct Player *p = o;

    if ((s8)gUnk_030019AC->x34 == 0 || (((struct ActList *)gUnk_030019AC->x84)->xC & 0x1000000)) {
        if ((s8)gUnk_03001C78->x34 == 0)
            return;
    }
    ((struct AnimEntry *)p->xA0)->x34(o);
    for (i = 0; i < 3; i++)
        sub_08061188(gUnk_03001D10[i]);
    if (gUnk_03001A1C & 0x2000) {
        sub_08060B30();
        sub_0805FAE8();
    }
}
