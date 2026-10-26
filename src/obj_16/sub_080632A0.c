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
    u8 pad_00[0xC];
    u32 xC;
};

extern u8 gUnk_03001B54;
extern u16 gUnk_030006DE;
extern u32 gUnk_03001A1C;
extern u32 gUnk_030019A0;
extern struct Player *gUnk_030019AC;
extern u8 gUnk_03001978;
extern u8 gUnk_030019A8;

void *memset(void *, int, u32);
void sub_0803ED98(struct Player *, struct Cmd *, u16);
void sub_080410B4(s32 slot, s32 sound, s32 c);
void sub_0804138C(u32 type, u32 dir, u32 x, u32 y);

void sub_080632A0(void)
{
    if (gUnk_03001B54 && gUnk_030006DE == 0 && !(gUnk_03001A1C & 0x75F00) && !(gUnk_030019A0 & 0x40000)) {
        struct Player *m = gUnk_030019AC;
        if (m->x5C & 0x2000000) {
            struct Player *p;
            s16 *hb;
            s32 r, t, l, b, pl, pr, pt, pb;
            p = &gPlayer[m->x48];
            l = m->boxLeft;
            r = m->boxRight;
            t = m->boxTop;
            b = m->boxBottom;
            hb = (s16 *)p->hitbox;
            pl = p->x + hb[2];
            pr = p->x + hb[3];
            pt = p->y + hb[0];
            pb = p->y + hb[1];
            if (r > pl && l < pr && t < pb && b > pt) {
                if (m->x40 == 0) {
                    struct Cmd c0;
                    struct Cmd *s = &c0;
                    memset(s, 0, sizeof(*s));
                    s->x00 = 0x25;
                    s->x02 = 0x1B;
                    s->x1C = 0x800;
                    sub_0803ED98(gUnk_030019AC, s, 0x1B);
                } else {
                    struct Cmd c1;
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
            sub_0804138C(10, 0, (u32)(gUnk_030019AC->x << 8) >> 16, (u32)(gUnk_030019AC->y << 8) >> 16);
        } else if (m->x04 != 0x1E && m->x04 != 0x22) {
            sub_080410B4(m->x3D, 0x49, 0);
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
        gUnk_030006DE = 0xB4;
    }
    gUnk_03001B54 = 0;
}