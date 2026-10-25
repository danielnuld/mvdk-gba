/* NONMATCHING: ROM stores x43 as 'ldrb r5 (old); ... movs r0,#0xff; orrs r0,r5; strb' and keeps p in r2, &x43 in r4
 * (r4 first holds &gUnk_03001A5C). Plain 'x43 = -1' / 'x43 |= 0xFF' fold to a constant; the bitfield pair below
 * gives the old-byte load but two orrs (0x7F, 0x80), and p lands in r4, &x43 in ip. */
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
    struct LinkBits { u8 lo:7; u8 hi:1; } *link;

    if (gUnk_03001A1C & 0x4000)
        return 0;
    v = gUnk_03001A5C;
    if (v == 0) {
        gUnk_030019FC = v;
        link = (struct LinkBits *)&p->x43;
        if (p->x43 < 0) {
            if (p->x0B == -1) {
                gUnk_03001A40 = v;
                gUnk_030019F0 = v;
                if ((u16)(gUnk_030019AC->x04 - 0x19) <= 10)
                    return 1;
                if (((struct ActionList *)gUnk_030019AC->x84)->x0C & 0x1000000)
                    return 1;
                link->lo = 0x7F; link->hi = 1;
                return 1;
            } else {
                struct Player *o = &gPlayer[p->x0B];
                if (o->x00 == 0x7A && gUnk_030019AC->y >= o->y - 0x1000) {
                    gUnk_03001A40 = v;
                    gUnk_030019F0 = v;
                    link->lo = 0x7F; link->hi = 1;
                    return 1;
                }
            }
        }
    } else {
        gUnk_03001A5C = v & 0x7F;
        if (gUnk_03001A5C == 6)
            sub_0802D140(&p->boxLeft, v >> 16);
    }
    return 0;
}
