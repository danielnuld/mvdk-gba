#include "player.h"

struct Box {
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
};

struct ActionList {
    u8 pad_00[0x8];
    u32 x08;
    u32 x0C;
};

#define LIST(o) ((struct ActionList *)(o)->x84)

extern struct Player *gUnk_030019AC;
extern u32 gUnk_030019A0;

s8 sub_0803F9A8(struct Player *, s16, s16);
u8 sub_08006710(struct Box *box);
void sub_08071990(u32, u32, u32, u32, u32, u32, u32);

/* a platform p carrying gUnk_030019AC (its x43 = p's slot): keeps him 31 px above p's y, moves him with p's x30
 * (types 0x87/0x88), and drops him (x43 = -1, p->x4C = -1) when he walks off or gets squeezed (gUnk_030019A0 bit
 * 0x2000000, sound 0x6A); not carried yet: picks him up when he stands on it (x4C = p's slot) */
void sub_08040144(struct Player *p)
{
    s32 ny;
    s16 *h;
    s32 left, right;
    struct Box box;

    if (gUnk_030019AC->x43 > 0 && p->x3D == gUnk_030019AC->x43) {
        ny = p->y - 0x1F00;
        if (LIST(gUnk_030019AC)->x0C & 2) {
            gUnk_030019AC->x43 = -1;
            p->x4C = -1;
        }
        if (LIST(gUnk_030019AC)->x0C & 0x1000000) {
            s16 *hb = (s16 *)gUnk_030019AC->x64;
            s32 l = gUnk_030019AC->x + hb[2];
            s32 r = gUnk_030019AC->x + hb[3];

            if (p->boxLeft > r || p->boxRight < l) {
                gUnk_030019AC->x43 = -1;
                p->x4C = -1;
                return;
            }
            gUnk_030019AC->x50 = 0;
            gUnk_030019AC->x32 = 0;
            gUnk_030019AC->y = ny;
            gUnk_030019AC->oam.y = ny >> 8;
            return;
        }
        if ((u16)(gUnk_030019AC->x04 - 0x19) <= 10) {
            if (gUnk_030019AC->x04 == 0x1C || gUnk_030019AC->x04 == 0x20) {
                gUnk_030019AC->x43 = -1;
                p->x4C = -1;
                return;
            }
            gUnk_030019AC->x50 = 0;
            gUnk_030019AC->x32 = 0;
            gUnk_030019AC->y = ny;
            gUnk_030019AC->oam.y = ny >> 8;
            return;
        }
        if (!sub_0803F9A8(gUnk_030019AC, 0, p->x32 < 0 ? -0x100 : 0x100)) {
            if (gUnk_030019A0 & 0x2000000) {
                gUnk_030019AC->x50 = 0;
                gUnk_030019AC->x32 = 0;
                gUnk_030019AC->y = ny;
                gUnk_030019AC->oam.y = ny >> 8;
                return;
            }
            if (p->x32 < 0) {
                gUnk_030019A0 |= 0x2000000;
                sub_08071990(0x6A, 8, 0x10, 0x40, 0, 0x80, 0);
                p->x4C = -1;
                return;
            }
            gUnk_030019AC->y -= 0x100;
            gUnk_030019AC->x43 = -1;
            gUnk_030019AC->x0B = -1;
            p->x4C = -1;
            return;
        }
        h = (s16 *)gUnk_030019AC->x64;
        left = h[2] + gUnk_030019AC->x;
        right = gUnk_030019AC->x + h[3];
        box.left = gUnk_030019AC->boxLeft + 0x100;
        box.right = gUnk_030019AC->boxRight - 0x100;
        box.top = gUnk_030019AC->boxTop;
        box.bottom = gUnk_030019AC->boxBottom;
        if (sub_08006710(&box)) {
            gUnk_030019A0 |= 0x2000000;
            sub_08071990(0x6A, 8, 0x10, 0x40, 0, 0x80, 0);
            p->x4C = -1;
            return;
        }
        if (p->x4C == 0) {
            s32 d = p->y - gUnk_030019AC->y;

            if (d >= 0 ? d > 0x2800 : gUnk_030019AC->y - p->y > 0x2800) {
                gUnk_030019AC->x43 = -1;
                p->x4C = -1;
                return;
            }
            if (p->x32 < 0) {
                if (gUnk_030019AC->x5C & 0x10) {
                    gUnk_030019A0 |= 0x2000000;
                    sub_08071990(0x6A, 8, 0x10, 0x40, 0, 0x80, 0);
                    p->x4C = -1;
                    return;
                }
                if (!sub_0803F9A8(gUnk_030019AC, 0, -0x100)) {
                    gUnk_030019A0 |= 0x2000000;
                    sub_08071990(0x6A, 8, 0x10, 0x40, 0, 0x80, 0);
                    p->x4C = -1;
                    return;
                }
            }
        }
        gUnk_030019AC->x50 = 0;
        gUnk_030019AC->x32 = 0;
        gUnk_030019AC->y = ny;
        if ((u16)(p->x00 - 0x87) <= 1)
            gUnk_030019AC->x += p->x30;
        gUnk_030019AC->oam.x = gUnk_030019AC->x >> 8;
        gUnk_030019AC->oam.y = gUnk_030019AC->y >> 8;
        if (p->boxLeft > right || p->boxRight < left) {
            gUnk_030019AC->x43 = -1;
            p->x4C = -1;
        }
    } else if (gUnk_030019AC->x4C == p->x3D && !(LIST(gUnk_030019AC)->x0C & 2)) {
        if (gUnk_030019AC->x5C & 1) {
            if ((LIST(p)->x08 & 0x80000) && (LIST(gUnk_030019AC)->x0C & 0x4000) && !(gUnk_030019A0 & 0x1000000)) {
                gUnk_030019A0 |= 0x1000000;
                sub_08071990(0x6A, 8, 0x10, 0x40, 0, 0x80, 0);
            }
            p->x4C = -1;
            gUnk_030019AC->x0B = -1;
        } else if ((p->x5C & 1) && gUnk_030019AC->x32 >= 0) {
            gUnk_030019AC->x43 = gUnk_030019AC->x4C;
            gUnk_030019AC->x50 = 0;
            gUnk_030019AC->x32 = 0;
            gUnk_030019AC->y = p->y - 0x1F00;
            gUnk_030019AC->oam.y = gUnk_030019AC->y >> 8;
        }
    }
}
