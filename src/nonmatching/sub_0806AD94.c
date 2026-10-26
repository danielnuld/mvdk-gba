/* NONMATCHING: ROM reloads gUnk_030006E4->x08/x0C in the second statement of each x34&1 arm (we CSE it), so regs differ there only */
#include "obj19ctx.h"

struct Cmd {
    u16 x00;
    u16 x02;
    u8 pad04[0x24];
};

extern struct Player *gPlayer;
extern u32 gUnk_03001A1C;
extern u32 gUnk_030019A0;
extern s16 gUnk_03001D58, gUnk_03001D5C, gUnk_03001D64, gUnk_03001D68;

void *memset(void *, int, u32);
void sub_080720AC(void);
void sub_08039B64(u32 slot);
void sub_0803ED98(struct Player *, struct Cmd *, u16);
void sub_0804138C(u32 type, u32 dir, u16 x, u16 y);
void sub_0806C7CC(void);
u8 sub_08038DF4(u32, u32, u32, u32, u32, u32);

u8 sub_0806AD94(struct Player *o)
{
    struct Player *p;
    struct Cmd *c;
    struct Cmd cmd;

    if (o->x4C >= 0) {
        p = gPlayer + o->x4C;
        if (p->x00 == 0xB0 && (((struct Obj19List *)p->x84)->x0C & 0x800000) && p->x04 != 5 && p->x04 != 6
            && p->x04 != 7 && p->x04 != 8) {
            o->x34--;
            if ((s8)o->x34 > 0) {
                c = &cmd;
                memset(c, 0, sizeof(*c));
                c->x02 = 2;
                sub_08071990(0xEE, 8, 0x10, 0x40, 0, 0x80, 0);
                sub_0803ED98(gUnk_030006E4->x04, c, 2);
                sub_0804A748(&gUnk_030006E4->x18, o, 5, o->x40, gUnk_030006E4->x10, gUnk_086691BC);
                gUnk_030006E4->x1B3 = 0;
                switch ((s8)(o->x34 - 1)) {
                case 5:
                    sub_0804A748(&gUnk_030006E4->x18, gUnk_030006E4->x08, 0x2E, gUnk_030006E4->x08->x40,
                                 gUnk_030006E4->x11, gUnk_086660E0[gUnk_030006E4->x1AC]);
                    sub_08038DF4(0xFF, 0x27, 0, (u16)((gUnk_030006E4->x08->x >> 8) + 0x10),
                                 (u16)(gUnk_030006E4->x08->y << 8 >> 16), 0);
                    break;
                case 4:
                    sub_0804A748(&gUnk_030006E4->x18, gUnk_030006E4->x0C, 0x2E, gUnk_030006E4->x0C->x40,
                                 gUnk_030006E4->x11, gUnk_086660E0[gUnk_030006E4->x1AD]);
                    sub_08038DF4(0xFF, 0x27, 0, (u16)((gUnk_030006E4->x0C->x >> 8) + 0x10),
                                 (u16)(gUnk_030006E4->x0C->y << 8 >> 16), 0);
                    break;
                case 3:
                    sub_0804A748(&gUnk_030006E4->x18, gUnk_030006E4->x08, 0x2E, gUnk_030006E4->x08->x40,
                                 gUnk_030006E4->x11, gUnk_086660E0[gUnk_030006E4->x1AC]);
                    sub_08038DF4(0xFF, 0x27, 0, (u16)((gUnk_030006E4->x08->x >> 8) + 0x10),
                                 (u16)((gUnk_030006E4->x08->y >> 8) + 8), 0);
                    break;
                case 2:
                    sub_0804A748(&gUnk_030006E4->x18, gUnk_030006E4->x0C, 0x2E, gUnk_030006E4->x0C->x40,
                                 gUnk_030006E4->x11, gUnk_086660E0[gUnk_030006E4->x1AD]);
                    sub_08038DF4(0xFF, 0x27, 0, (u16)((gUnk_030006E4->x0C->x >> 8) + 0x10),
                                 (u16)((gUnk_030006E4->x0C->y >> 8) + 8), 0);
                    break;
                case 1:
                    sub_0804A748(&gUnk_030006E4->x18, gUnk_030006E4->x08, 0x2E, gUnk_030006E4->x08->x40,
                                 gUnk_030006E4->x11, gUnk_086660E0[gUnk_030006E4->x1AC]);
                    sub_08038DF4(0xFF, 0x27, 0, (u16)((gUnk_030006E4->x08->x >> 8) + 0x10),
                                 (u16)((gUnk_030006E4->x08->y >> 8) + 0x10), 0);
                    break;
                case 0:
                    sub_0804A748(&gUnk_030006E4->x18, gUnk_030006E4->x0C, 0x2E, gUnk_030006E4->x0C->x40,
                                 gUnk_030006E4->x11, gUnk_086660E0[gUnk_030006E4->x1AD]);
                    sub_08038DF4(0xFF, 0x27, 0, (u16)((gUnk_030006E4->x0C->x >> 8) + 0x10),
                                 (u16)((gUnk_030006E4->x0C->y >> 8) + 0x10), 0);
                    sub_0806C7CC();
                    break;
                }
                if (o->x34 & 1) {
                    struct Obj19Ctx *g = gUnk_030006E4;

                    gUnk_03001D64 = (g->x108 * 0x100 - g->x08->x) >> 5;
                    gUnk_03001D68 = -((g->x10A * 0x100 - g->x08->y) >> 5);
                    sub_0804A748(&g->x18, g->x08, 0xE, g->x08->x40, g->x11, gUnk_086660E0[g->x1AC]);
                } else {
                    struct Obj19Ctx *g = gUnk_030006E4;

                    gUnk_03001D58 = (g->x0C->x - g->x10C * 0x100) >> 5;
                    gUnk_03001D5C = -((g->x10E * 0x100 - g->x0C->y) >> 5);
                    sub_0804A748(&g->x18, g->x0C, 0xF, g->x0C->x40, g->x11, gUnk_086660E0[g->x1AD]);
                }
                gUnk_03001A1C |= 0x20000000;
                sub_0804138C(0x12, 0, o->x << 8 >> 16, o->y << 8 >> 16);
            } else {
                gUnk_03001A1C |= 0x800000;
                gUnk_030006E4->x119 = 1;
                sub_080720AC();
                sub_08071990(0xF2, 8, 0x10, 0x40, 0, 0x80, 0);
                sub_08039B64(gUnk_030006E4->x04->x3D);
                sub_0804A748(&gUnk_030006E4->x18, o, 6, o->x40, gUnk_030006E4->x10, gUnk_086691BC);
                sub_0804A748(&gUnk_030006E4->x18, gUnk_030006E4->x08, 0x2F, gUnk_030006E4->x08->x40,
                             gUnk_030006E4->x11, gUnk_086660E0[gUnk_030006E4->x1AC]);
                sub_0804A748(&gUnk_030006E4->x18, gUnk_030006E4->x0C, 0x2F, gUnk_030006E4->x0C->x40,
                             gUnk_030006E4->x11, gUnk_086660E0[gUnk_030006E4->x1AD]);
                gUnk_03001D64 = 0;
                gUnk_03001D68 = 0;
                gUnk_03001D58 = 0;
                gUnk_03001D5C = 0;
                gUnk_030019A0 |= 0x40000;
                sub_0804138C(0x12, 0, o->x << 8 >> 16, o->y << 8 >> 16);
            }
            o->x4C = -1;
            o->x5C &= 0xFFFFFF00;
            return 1;
        }
        o->x4C = -1;
        o->x5C &= 0xFFFFFF00;
    }
    return 0;
}
