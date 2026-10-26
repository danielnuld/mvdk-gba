#include "player.h"

struct AnimFn {
    u8 pad_00[0x34];
    void (*x34)(struct Player *);
};

extern struct Player *gUnk_030019AC;
extern struct Player *gUnk_03001C78;
extern u16 gUnk_030006DE;

s32 sub_080632A0();

s32 sub_08063630(struct Player *o)
{
    struct Player *p = o;

    if ((*(s8 *)&gUnk_030019AC->x34 && !(((u32 *)gUnk_030019AC->x84)[3] & 0x1000000)) || *(s8 *)&gUnk_03001C78->x34) {
        ((struct AnimFn *)p->xA0)->x34(o);
        sub_080632A0();
        if (gUnk_030006DE)
            gUnk_030006DE--;
    }
}