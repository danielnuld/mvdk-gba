#include "player.h"

struct Cmd {
    u8 x00;
    u8 pad01;
    u16 x02;
    u8 pad04[0x18];
    u32 x1C;
    u8 pad20[0x8];
};

struct ActList {
    u8 pad_00[1];
    u8 x01;
    u8 pad_02[0xA];
    u32 xC;
};

extern struct Player *gUnk_030019AC;
extern u16 gUnk_030005DE;
extern u32 gUnk_03001A1C;
extern u8 gUnk_03001978;
extern u8 gUnk_030019A8;

void *memset(void *, int, u32);
void sub_0803ED98(struct Player *, struct Cmd *, u16);
void sub_080410B4(s32 slot, s32 sound, s32 c);
void sub_0804138C(u32 type, s32 dir, u16 x, u16 y);

void sub_0805FC7C(void)
{
    struct Cmd c0;
    struct Cmd c1;
    struct Player *o;
    struct Player *q;

    if (gUnk_030005DE == 0) {
        o = gUnk_030019AC;
        if ((u16)(o->x04 - 0x1B) > 7) {
            if (o->x5C & 0x2000000) {
                s32 t, l, r, b, x1, x2, y1, y2;
                q = &gPlayer[o->x48];
                l = o->boxLeft;
                r = o->boxRight;
                t = o->boxTop;
                b = o->boxBottom;
                x1 = q->x + ((s16 *)q->hitbox)[2];
                x2 = q->x + ((s16 *)q->hitbox)[3];
                y1 = q->y + ((s16 *)q->hitbox)[0];
                y2 = q->y + ((s16 *)q->hitbox)[1];
                if (r > x1 && l < x2 && t < y2 && b > y1) {
                    if (o->x40 == 0) {
                        struct Cmd *s = &c0;
                        memset(s, 0, sizeof(*s));
                        s->x00 = 0x25;
                        s->x02 = 0x1B;
                        s->x1C = 0x800;
                        sub_0803ED98(gUnk_030019AC, s, 0x1B);
                    } else {
                        struct Cmd *s = &c1;
                        memset(s, 0, sizeof(*s));
                        s->x00 = 0x25;
                        s->x02 = 0x1F;
                        s->x1C = 0x800;
                        sub_0803ED98(gUnk_030019AC, s, 0x1F);
                    }
                }
                sub_080410B4(gUnk_030019AC->x3D, 0x28, 0);
                gUnk_03001978 = 0;
                sub_0804138C(0xA, 0, (u32)(gUnk_030019AC->x << 8) >> 16, (u32)(gUnk_030019AC->y << 8) >> 16);
            } else {
                sub_080410B4(o->x3D, 0x10, 0);
                gUnk_03001A1C |= 0x10000000;
                gUnk_030019AC->x34--;
                if ((s8)gUnk_030019AC->x34 <= 0) {
                    if (((struct ActList *)gUnk_030019AC->x84)->xC & 0x4000)
                        gUnk_030019A8 = 1;
                    else
                        gUnk_03001978 = 3;
                } else {
                    gUnk_03001978 = 2;
                }
            }
            gUnk_030005DE = 0xB4;
        }
    }
}
