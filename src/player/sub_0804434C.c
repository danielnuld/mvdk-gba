#include "player.h"

struct ActionList {
    u8 pad_00[0xC];
    u32 x0C;
};

extern u32 gUnk_03001A1C;
extern u32 gUnk_03001A5C;
extern u8 gUnk_030019FC;
extern u8 gUnk_03001A40;
extern u8 gUnk_030019F0;
extern struct Player *gUnk_030019AC;

void sub_0802D140(s32 *box, u32 arg);

u8 sub_0804434C(struct Player *p)
{
    u32 v;
    struct Link { u16 v:8; } *link; /* x43 as an 8-bit field of a u16 unit: set to 0xFF by a read-or-write */

    if (gUnk_03001A1C & 0x4000)
        return 0;
    v = gUnk_03001A5C;
    if (v == 0) {
        gUnk_030019FC = v;
        link = (struct Link *)&p->x43;
        if (p->x43 < 0) {
            if (p->x0B == -1) {
                gUnk_03001A40 = v;
                gUnk_030019F0 = v;
                if ((u16)(gUnk_030019AC->x04 - 0x19) <= 10)
                    return 1;
                if (((struct ActionList *)gUnk_030019AC->x84)->x0C & 0x1000000)
                    return 1;
                link->v = 0xFF;
                return 1;
            } else {
                if (gPlayer[p->x0B].x00 == 0x7A && gUnk_030019AC->y >= gPlayer[p->x0B].y - 0x1000) {
                    gUnk_03001A40 = v;
                    gUnk_030019F0 = v;
                    link->v = 0xFF;
                    return 1;
                }
            }
        }
    } else {
        u32 arg = v >> 16;
        gUnk_03001A5C = v & 0x7F;
        if (gUnk_03001A5C == 6)
            sub_0802D140(&p->boxLeft, arg);
    }
    return 0;
}
