#include "player.h"

struct ActionList {
    u8 x00;
    u8 x01;  /* width in px */
    u8 x02;  /* height in px */
};

#define LIST(o) ((struct ActionList *)(o)->x84)

extern struct Player *gUnk_03001BD4;
extern struct Player *gUnk_030019AC;
extern u32 gUnk_030019A0;

/* p's bottom center is within 1 px of (gUnk_03001BD4's position + (8, 16)), and gUnk_030019AC's bottom is on the
 * same row with its center less than 40 px away: sets gUnk_030019A0 bit 0x2000 */
u8 sub_08046D78(struct Player *p)
{
    s32 cx = (p->x >> 8) + LIST(p)->x01 / 2;
    s32 cy = (p->y >> 8) + LIST(p)->x02;
    s32 ox = (gUnk_03001BD4->x >> 8) + 8;
    s32 oy = (gUnk_03001BD4->y >> 8) + 0x10;

    if ((cx - ox) * (cx - ox) + (cy - oy) * (cy - oy) <= 2 && cy == oy) {
        struct Player *q = gUnk_030019AC;

        if ((q->y >> 8) + LIST(q)->x02 == cy) {
            s32 mx = (q->x >> 8) + LIST(q)->x01 / 2;

            if ((mx - cx >= 0 ? mx - cx : cx - mx) <= 0x27) {
                gUnk_030019A0 |= 0x2000;
                return 1;
            }
        }
    }
    return 0;
}
