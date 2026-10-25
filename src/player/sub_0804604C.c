#include "player.h"

struct Box {
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
};

extern u8 gUnk_03001990;
extern u8 gUnk_03001B68;
extern u8 gUnk_03001B64;
extern u8 gUnk_03001B74;
extern u8 gUnk_03001B5C;

s32 sub_08002580(s32 x, s32 y, s32 w, s32 h, s32 *a, s32 *b, s32 *c, u8 d);
u32 sub_080066FC(struct Box *, s32, s32, s32);

u8 sub_0804604C(struct Player *p)
{
    struct Box box1, box2;
    s32 a, b, c;
    s8 i;

    if ((gUnk_03001990 & 4) && p->x04 == 0x1C2) {
        for (i = -16; i < -8; i++) {
            s16 *hb = (s16 *)p->hitbox;
            if (sub_08002580(p->x + hb[2] + (i << 8), p->y + p->x32 + hb[1] - 0x800, hb[3] - hb[2], 0x100, &a, &b, &c, 8)) {
                if (a > 0)
                    return 0;
                box1.left = p->boxLeft;
                box1.right = p->boxRight;
                box1.top = p->boxTop;
                box1.bottom = p->boxBottom;
                if (!(sub_080066FC(&box1, i << 8, 0, 0) & 0x7F)) {
                    p->x += -0x800 + a;
                    gUnk_03001B68 = 0;
                    gUnk_03001B64 = 0;
                    gUnk_03001B74 = 0;
                    gUnk_03001B5C = 0;
                    return 1;
                }
            }
        }
    } else if ((gUnk_03001990 & 8) && p->x04 == 0x1C4) {
        for (i = 16; i > 8; i--) {
            s16 *hb = (s16 *)p->hitbox;
            if (sub_08002580(p->x + hb[2] + (i << 8), p->y + p->x32 + hb[1] - 0x800, hb[3] - hb[2], 0x100, &a, &b, &c, 8)) {
                if (a < 0)
                    return 0;
                box2.left = p->boxLeft;
                box2.right = p->boxRight;
                box2.top = p->boxTop;
                box2.bottom = p->boxBottom;
                if (!(sub_080066FC(&box2, i << 8, 0, 0) & 0x7F)) {
                    p->x += 0x800 + a;
                    gUnk_03001B68 = 0;
                    gUnk_03001B64 = 0;
                    gUnk_03001B74 = 0;
                    gUnk_03001B5C = 0;
                    return 1;
                }
            }
        }
    }
    return 0;
}
