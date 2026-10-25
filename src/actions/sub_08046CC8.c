#include "player.h"

struct ActionList {
    u8 pad_00;
    u8 x01;
    u8 x02;
};

#define LIST(o) ((struct ActionList *)(o)->x84)

extern u32 gUnk_03001A1C;
extern struct Player *gUnk_030019AC;
extern u32 gUnk_030019A0;

u8 sub_08046CC8(struct Player *p)
{
    u32 flags = gUnk_03001A1C;
    struct Player *m;
    s32 py, my;

    if (!(flags & 0x10))
        return 0;
    m = gUnk_030019AC;
    if (m->x04 <= 0x154)
        return 0;
    if (m->x04 > 0x168)
        return 0;
    if ((u16)(m->x04 - 0x157) <= 0xD)
        return 0;
    {
        s32 px = (p->x >> 8) + (LIST(p)->x01 >> 1);
        s32 mx;

        py = (p->y >> 8) + LIST(p)->x02;
        mx = (m->x >> 8) + (LIST(m)->x01 >> 1);
        my = (m->y >> 8) + LIST(m)->x02;
        if ((px - mx) * (px - mx) + (py - my) * (py - my) > 5)
            return 0;
    }
    if (py != my)
        return 0;
    gUnk_03001A1C = flags | 0x100;
    gUnk_030019A0 |= 0x80000000;
    return 1;
}
