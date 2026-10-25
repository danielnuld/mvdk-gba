/* NONMATCHING: 2 instructions differ, register allocation only: after the second sub_08038DF4 call the gPlayer base
 * should be loaded into r1 and the object computed as "adds r0, r0, r1" (mul + base); here it is r3 and
 * "adds r0, r3, r0". Reusing h as the base temp is what got this close. */
#include "player.h"

struct Box {
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
};

struct Nibbles {
    u8 lo:4;
    u8 hi:4;
};

extern struct { u8 pad[0x12]; s16 x12; } gUnk_03000B90;
extern u8 gUnk_03001D48;
extern struct { u8 pad[0x48]; u32 x48; } *gUnk_030019AC;

void sub_08071990(u32, u32, u32, u32, u32, u32, u32);
void sub_08039B64(u32);
u8 sub_08038DF4(u32, u32, u32, u32, u32, u32);
void sub_08030E30(struct Box *);

#define X81(p) ((struct Nibbles *)((u8 *)(p) + 0x81))

#define BLINK(p)                                            \
    {                                                       \
        if (X81(p)->hi == 4) {                              \
            X81(p)->hi = 5;                                 \
            sub_08071990(0x80, 8, 0x10, 0x40, 0, 0x80, 0);    \
        } else {                                            \
            X81(p)->hi = 4;                                 \
        }                                                   \
        p->x92 = 0;                                         \
    }

void sub_0803C4C8(struct Player *p)
{
    struct Box box;
    s32 x, y;
    u8 id;
    s16 *h;
    struct Player *o;

    if (p->x90 <= 120) {
        if (p->x92 == 20)
            BLINK(p);
    } else if (p->x90 <= 240) {
        if (p->x92 == 10)
            BLINK(p);
    } else if (p->x92 == 4) {
        BLINK(p);
    }
    p->x92++;
    if (p->x90 <= 0x1A3) {
        p->x90++;
        return;
    }
    if (gUnk_03000B90.x12 == 5)
        gUnk_03001D48--;
    x = p->x;
    y = p->y;
    if (gUnk_030019AC->x48 == p->x3D) {
        sub_08039B64(p->x3D);
        gUnk_030019AC->x48 = id = sub_08038DF4(0xFF, 0xC1, 0, 0, 0, 0);
    } else {
        sub_08039B64(p->x3D);
        id = sub_08038DF4(0xFF, 0xC1, 0, 0, 0, 0);
        sub_08071990(0x81, 8, 0x10, 0x40, 0, 0x80, 0);
    }
    h = (s16 *)gPlayer;
    o = &((struct Player *)h)[id];
    {
        s32 nx = x - 0x800;
        s32 ny;

        o->x = nx;
        ny = y - 0x800;
        o->y = ny;
        h = (s16 *)o->x64;
        box.left = nx + h[2];
        box.right = nx + h[3];
        box.top = ny + h[0];
        box.bottom = ny + h[1];
    }
    sub_08030E30(&box);
}
