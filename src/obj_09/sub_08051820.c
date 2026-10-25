#include "player.h"

struct Pos {
    s32 x;
    s32 y;
};

/* the object's action list (x84) */
struct ActionList {
    u8 x00;
    u8 x01;
    u8 x02;
    u8 pad_03[0x9];
    u32 x0C;
};

#define ABS(v) ((v) >= 0 ? (v) : -(v))
#define LIST(o) ((struct ActionList *)(o)->x84)

extern struct Player *gUnk_030019AC;
extern u32 gUnk_03001A1C;
extern u32 gUnk_030019A0;
extern struct Pos gUnk_03000398;
extern u8 gUnk_030003AD;
extern u8 gUnk_080B77F4[];

u8 sub_080525B8(struct Player *p);
void sub_0802BC64(u8, u32);
void sub_080410B4(s32 slot, s32 sound, s32 c);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

/* stands on o (its top minus our action list's height) and lands by fall speed x50 */
#define LAND(p, o)                                                                       {                                                                                        (p)->y = (o)->y - (LIST(p)->x02 << 8);                                               if ((s32)(p)->x50 > 0x9100) {                                                            sub_0804A644(p, 0x38, (p)->x40, gUnk_030003AD, gUnk_080B77F4);                       gUnk_03001A1C |= 0x02010000;                                                         gUnk_030019A0 |= 0x20000000;                                                     } else if ((s32)(p)->x50 > 0x7100) {                                                     sub_0804A644(p, 0x37, (p)->x40, gUnk_030003AD, gUnk_080B77F4);                   } else if ((s32)(p)->x50 > 0x5100) {                                                     sub_0804A644(p, 0x36, (p)->x40, gUnk_030003AD, gUnk_080B77F4);                   } else {                                                                                 sub_0804A644(p, 0x35, (p)->x40, gUnk_030003AD, gUnk_080B77F4);                   }                                                                                }

void sub_08051820(struct Player *p)
{
    s32 x;
    struct Player *o;
    u32 hit = (p->x5C & 0xF0) >> 4;

    if (sub_080525B8(p))
        return;
    if (p->x35 != 0) {
        sub_0802BC64(p->x35 - 1, 2);
        p->x35 = 0;
        p->x5C &= ~0xFF;
        x = p->x + (LIST(p)->x01 << 7) - gUnk_03000398.x;
        if (ABS(x - 0x800) > 0x7FF)
            sub_0804A644(p, 0x1E, p->x40, gUnk_030003AD, gUnk_080B77F4);
        else
            sub_0804A644(p, 0x1F, p->x40, gUnk_030003AD, gUnk_080B77F4);
        sub_080410B4(p->x3D, 0x45, 0);
        return;
    }
    if (p->x5C & 0xF) {
        o = &gPlayer[p->x4C];
        if (o->x00 == 0x96 || o->x00 == 0x7B) {
            sub_0804A644(p, 0x23, p->x40, gUnk_030003AD, gUnk_080B77F4);
            p->x3A = 0;
            return;
        }
        if (o->x00 == 0x7C) {
            if (LIST(o)->x0C & 0x800000) {
                sub_0804A644(p, 0x29, p->x40, gUnk_030003AD, gUnk_080B77F4);
                return;
            }
            if (LIST(o)->x0C & 0x4000) {
                LAND(p, o);
                return;
            }
        } else if (o->x00 == 0x7D) {
            if (LIST(o)->x0C & 0x400) {
                LAND(p, o);
                return;
            }
        } else if (o->x00 == 0x7E) {
            if (LIST(o)->x0C & 0x400) {
                LAND(p, o);
                return;
            }
        } else if (o->x00 == 0x7F) {
            if (LIST(o)->x0C & 0x400) {
                LAND(p, o);
                return;
            }
        }
    }
    if (hit & 4) {
        p->x5C &= ~0xFF;
        if ((s32)p->x50 > 0x9100) {
            sub_0804A644(p, 0x38, p->x40, gUnk_030003AD, gUnk_080B77F4);
            gUnk_03001A1C |= 0x02010000;
            gUnk_030019A0 |= 0x20000000;
        } else if ((s32)p->x50 > 0x5100) {
            sub_0804A644(p, 0x36, p->x40, gUnk_030003AD, gUnk_080B77F4);
        } else {
            sub_0804A644(p, 0x35, p->x40, gUnk_030003AD, gUnk_080B77F4);
        }
    }
}
