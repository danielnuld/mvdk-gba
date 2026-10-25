#include "player.h"

struct Action {
    u8 pad00[0x6];
    u8 x06;
};

extern u8 gUnk_0300194C;
extern u8 gUnk_03001A40;
extern u8 gUnk_030019F0;
extern u8 gUnk_030019FC;

u32 sub_080066FC(s32 *box, s32 dx, s32 dy, s32 c);

u8 sub_080445E0(struct Player *p, struct Action *a)
{
    u32 flags = p->x5C;

    if (((flags & 0xF0) >> 4) & a->x06) {
        if (p->x00 == 0) {
            s32 box[4];
            u32 r;
            s16 *h = (s16 *)p->x64;

            gUnk_0300194C = 0;
            p->x50 = 0;
            box[0] = p->x + h[2];
            box[2] = p->x + h[3];
            box[1] = p->y + h[0];
            box[3] = p->y + h[1];
            if ((flags & 0xF) == 0) {
                gUnk_03001A40 = 0;
                gUnk_030019F0 = 0;
            }
            r = sub_080066FC(box, 0, 0x100, 0);
            if (r != 0 && ((r &= 0x7F) == 0xB || r == 0xA))
                gUnk_030019FC = 8;
        }
        return 1;
    }
    return 0;
}
