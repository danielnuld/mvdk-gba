/* NONMATCHING: register allocation/hoisting order (pos address hoisted before the list load in the ROM, spills differ); logic complete */
#include "global.h"

struct Ent { u16 v; s16 pad; s16 x; s16 y; };
struct Hdr { u8 pad[0x18]; u16 n; u16 pad2; u16 off; };
struct Tab { u32 pad0; u32 count; u8 pad[0x100]; struct Hdr *h[1]; };
struct Gfx { u8 pad[0x600C]; u16 map[1]; };
struct Gfx2 { u8 pad[0x800C]; u16 map[1]; };
struct Pos { s32 x, y; };
struct List { struct Ent e[30]; u32 n; };

extern u8 gUnk_030008E8;
extern struct List *gUnk_030008DC;
extern struct Pos gUnk_0807822C;
extern struct Gfx2 *gUnk_0807820C;
extern u8 gUnk_03000934;
extern s32 gUnk_03000928;
extern u32 gUnk_0300092C;
extern s32 gUnk_030008D0;
extern struct Tab *gUnk_08078210;
extern struct Pos gUnk_030008C8;
extern s32 gUnk_030008EC;
extern u8 *gUnk_03000924;

void sub_08005EE4(void);
u8 *sub_080064A0(u8 *p);
void sub_08002160();
void sub_08001FD8();
s32 sub_08040D94(u8 slot);
s32 sub_08040DCC(u8 slot);
u16 sub_08040E04(u8 id);
u8 sub_08038DF4(u32, u32, u32, u32, u32, u32);
u8 sub_08038BA4(u8);
s32 sub_08001CE0();
void sub_08039B64(u8 slot);
s32 sub_08001DBC();

static inline s32 tile(s32 a, s32 b)
{
    return ((((b >> 5) << (gUnk_030008E8 + 5)) + (b & 0x1f)) * 0x20) + ((a >> 5) * 0x400 + (a & 0x1f));
}

void sub_08005FA0(void)
{
    struct Ent *e = gUnk_030008DC->e;
    struct Ent *end = e + gUnk_030008DC->n;
    volatile struct Pos *pos = &gUnk_0807822C;

    while (e < end) {
        s32 y = e->y + pos->y;
        s32 x = e->x + pos->x;
        gUnk_0807820C->map[tile(x, y)] = e->v;
        e++;
    }
    sub_08005EE4();
    if (gUnk_03000934 == 0 && gUnk_03000928 <= 8) {
        u32 idx = gUnk_0300092C;
        if (idx < gUnk_08078210->count) {
            struct Hdr *h = gUnk_08078210->h[idx];
            u32 cnt;
            if ((u32)(gUnk_030008D0 - 2) < 2) {
                struct Pos *pp = &gUnk_030008C8;
                struct Pos *pp = &gUnk_030008C8;
                struct Hdr *o = *(struct Hdr * volatile *)&gUnk_08078210->h[idx];
                if (o != 0) {
                    struct Ent *p = (struct Ent *)sub_080064A0((u8 *)o);
                    struct Ent *pe = p + o->n;
                    for (; p < pe; p++) {
                        s32 pt[2];
                        pt[1] = p->y + pp->y;
                        pt[0] = p->x + pp->x;
                        sub_08002160(pt);
                    }
                }
            }
            if (gUnk_030008D0 == 1 || gUnk_030008D0 == 3)
                sub_08001FD8(&gUnk_030008C8, gUnk_0300092C);
            {
                struct Ent *p = (struct Ent *)((u8 *)h + (h->off + 0x20));
                struct Ent *pe = p + h->n;
                struct Ent *s = gUnk_030008DC->e;
                for (; p < pe; p++, s++) {
                    s32 y = p->y + gUnk_030008C8.y;
                    s32 x = p->x + gUnk_030008C8.x;
                    s32 t = tile(x, y);
                    u16 *m;
                    s->x = x;
                    s->y = y;
                    m = &gUnk_0807820C->map[t];
                    s->v = *m;
                    *m = p->v;
                }
            }
            cnt = h->n;
            gUnk_030008DC->n = cnt;
        } else {
            if (gUnk_030008D0 == 2 && gUnk_030008EC >= 0) {
                s32 w = sub_08040D94(gUnk_030008EC);
                s32 hg = sub_08040DCC(gUnk_030008EC);
                s32 j;
                struct Pos *pp = &gUnk_030008C8;
                for (j = 0; j < hg; j++) {
                    s32 i;
                    for (i = 0; i < w; i++) {
                        s32 pt[2];
                        pt[0] = pp->x + i;
                        pt[1] = pp->y + j;
                        sub_08002160(pt);
                    }
                }
            }
            if (gUnk_030008D0 == 1) {
                u8 id = sub_08038DF4(0x14, (u8)(gUnk_0300092C - gUnk_08078210->count), -1,
                                     (u32)(gUnk_030008C8.x << 19) >> 16, (u32)(gUnk_030008C8.y << 19) >> 16, 0);
                u32 hh = sub_08040E04(id);
                s32 res = sub_08001CE0(&gUnk_030008C8, ((hh & 0xFF) << 7) | id | 0x8000, sub_08038BA4(hh));
                if (res < 0) {
                    sub_08039B64(id);
                } else {
                    s32 w = sub_08040D94(id);
                    s32 hg = sub_08040DCC(id);
                    s32 x0 = gUnk_030008C8.x;
                    s32 y0 = gUnk_030008C8.y;
                    s32 y;
                    s32 i;
                    hg += y0;
                    for (y = y0; y < hg; y++) {
                        s32 k = y * 0x40 + x0;
                        s32 c = (x0 + w) - x0;
                        if (x0 < x0 + w) {
                            do {
                                ((struct Gfx *)gUnk_0807820C)->map[k] = res;
                                c--;
                                k++;
                            } while (c != 0);
                        }
                    }
                    for (i = 0; i < 3; i++)
                        sub_08001DBC(0, 0, 0, (u8)(*(u32 *)(gUnk_03000924 + i * 4 + 0x348) - 1));
                }
            }
            gUnk_030008DC->n = 0;
        }
    }
}
