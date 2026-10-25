#include "player.h"

struct Pos {
    s32 x;
    s32 y;
};

/* the object's action list (x84) */
struct ActionList {
    u8 x00;
    u8 x01;
};

#define ABS(v) ((v) >= 0 ? (v) : -(v))

extern u32 gUnk_03001A1C;
extern u32 gUnk_030019A0;
extern struct Pos gUnk_03000398;
extern u8 gUnk_030003AD;
extern u8 gUnk_080B77F4[];

u8 sub_080527DC(struct Player *p);
void sub_0802BC64(u8, u32);
void sub_080410B4(s32 slot, s32 sound, s32 c);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_08051594(struct Player *p)
{
    s32 x;
    u32 hit = (p->x5C & 0xF0) >> 4;

    if (sub_080527DC(p))
        return;
    if (p->x35 != 0) {
        sub_0802BC64(p->x35 - 1, 2);
        p->x35 = 0;
        p->x5C &= ~0xFF;
        x = p->x + (((struct ActionList *)p->x84)->x01 << 7) - gUnk_03000398.x;
        if (ABS(x - 0x800) > 0x7FF)
            sub_0804A644(p, 0x1E, p->x40, gUnk_030003AD, gUnk_080B77F4);
        else
            sub_0804A644(p, 0x1F, p->x40, gUnk_030003AD, gUnk_080B77F4);
        sub_080410B4(p->x3D, 0x45, 0);
        return;
    }
    if (hit & 4) {
        p->x5C &= ~0xFF;
        if (p->x04 == 0x19) {
            sub_0804A644(p, 7, p->x40, gUnk_030003AD, gUnk_080B77F4);
            return;
        }
        if ((s32)p->x50 > 0x9100) {
            sub_0804A644(p, 0x38, p->x40, gUnk_030003AD, gUnk_080B77F4);
            gUnk_03001A1C |= 0x02010000;
            gUnk_030019A0 |= 0x20000000;
        } else if ((s32)p->x50 > 0x5100) {
            sub_0804A644(p, 0x36, p->x40, gUnk_030003AD, gUnk_080B77F4);
        } else {
            sub_0804A644(p, 0x19, p->x40, gUnk_030003AD, gUnk_080B77F4);
        }
        return;
    }
    if (hit & 2) {
        p->x5C &= ~0xFF;
        sub_0804A644(p, 0x1A, 1, gUnk_030003AD, gUnk_080B77F4);
        return;
    }
    if (hit & 8) {
        p->x5C &= ~0xFF;
        sub_0804A644(p, 0x1A, 0, gUnk_030003AD, gUnk_080B77F4);
        return;
    }
    if (p->x5C & 4) {
        p->x5C &= ~0xFF;
        if (p->x00 == 7 || p->x04 == 0x17 || p->x04 == 0x18)
            sub_0804A644(p, 0x1B, p->x40, gUnk_030003AD, gUnk_080B77F4);
        return;
    }
    if (p->x43 > 0 && p->x04 == 0x19)
        sub_0804A644(p, 7, p->x40, gUnk_030003AD, gUnk_080B77F4);
}
