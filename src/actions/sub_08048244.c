#include "player.h"

struct Box {
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
};

u32 sub_080066FC(struct Box *, s32, s32, s32);

/* solid ground 1 px tall at the tile row 20 px above the bottom of the hitbox: snap y to the pixel */
u8 sub_08048244(struct Player *p)
{
    struct Box box;
    s16 *h = (s16 *)p->x64;

    box.left = p->x + h[2];
    box.top = (p->y + h[1] - 0x1400) & ~0xFF;
    box.right = p->x + h[3];
    box.bottom = box.top + 0x100;
    if (sub_080066FC(&box, 0, 0x100, 0)) {
        p->y &= ~0xFF;
        return 1;
    }
    return 0;
}
