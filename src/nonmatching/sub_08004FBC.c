/* NONMATCHING: only the prologue differs (20 diff lines): the ROM loads &gUnk_03000934 before the gUnk_03001708 test (a GCSE/PRE-style hoist this source does not trigger), which also swaps two entries of the first literal pool */
#include "global.h"

struct Cursor {
    s32 x;
    s32 y;
};

struct Part {
    u16 x00;
    u16 x02;
    s16 x04;
    s16 x06;
};

struct Piece {
    u16 w;
    u16 h;
    u8 pad04[0x14];
    u16 x18;
};

struct Gfx {
    u8 pad00[4];
    u32 count;
    u8 pad08[0x100];
    struct Piece *tab[1];
};

extern struct Cursor gUnk_030008C8;
extern u16 gKeysHeld;
extern u16 gKeysPressed;
extern u8 gUnk_03000004;
extern u8 gUnk_03000934;
extern u16 gUnk_03001708;
extern u8 gUnk_030008C4;
extern u8 gUnk_030008D4;
extern s32 gUnk_030008EC;
extern u8 gUnk_03000B60;
extern u8 gUnk_03000BD0;
extern u8 gUnk_030008E0;
extern s32 gUnk_03000928;
extern s32 gUnk_03000900[];
extern u32 gUnk_03000940[];
extern s32 gUnk_0300092C;
extern u8 *gUnk_03000924;
extern struct Gfx *gUnk_08078210;
struct Map {
    u8 pad[0x600C];
    u16 tiles[64 * 64];
};

extern struct Map *gUnk_0807820C;
extern volatile u16 gUnk_0400000A;
extern u16 gUnk_03000A0C;
extern s16 gUnk_03001720;
extern s16 gUnk_0300170C;
extern s32 gUnk_030008D0;
extern u32 gUnk_030008D8;

void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_080070E8(u32, u32);
void sub_08039B64(u32 a);
s32 sub_08006A34(void);
u8 sub_08038DF4(u32 a, u8 b, s32 c, u16 d, u16 e, u32 f);
s32 sub_08040D94(u8 slot);
s32 sub_08040DCC(u8 slot);
void sub_08033FAC(s16 x, s16 y);
struct Part *sub_080064A0(struct Piece *p);
u32 sub_08001DBC(struct Cursor *pos, s32 w, s32 h, u8 id);
u32 sub_08001F14(struct Cursor *pos);
void sub_0800EEC4(s32 x, s32 y, s32 w, s32 h, s32 f);
void sub_08008CE4(void);

#define TILE(x, y) (gUnk_0807820C->tiles[(y) * 64 + (x)])

void sub_08004FBC(void)
{
    s32 blocked = 0;
    u32 changed = 0;
    struct Cursor old = gUnk_030008C8;
    u16 held = gKeysHeld;
    s32 w, h;
    u32 ok;
    struct Cursor pos, pos2;
    struct Cursor *c;

    gUnk_03000004 <<= 2;
    if (gUnk_03001708 != 0) {
        gUnk_03000934 = 0;
        gUnk_030008D4 = 1;
        gUnk_030008C4 = 0x1E;
    }
    if (gUnk_030008C4 != 0) {
        gUnk_030008C4--;
    } else {
        gUnk_030008D4 ^= 1;
        gUnk_030008C4 = 0x1E;
        if (gUnk_030008D4 == 0)
            gUnk_030008C4 = 0xF;
    }
    if (gUnk_030008EC != -1) {
        sub_08039B64((u8)gUnk_030008EC);
        gUnk_030008EC = -1;
    }
    if ((gKeysHeld & 0x300) == 0x300) {
        if (gKeysPressed & 4) {
            sub_08071990(0x1E, 8, 0x10, 0x40, 0, 0x80, 0);
            gUnk_03000B60 ^= 1;
        } else if (gKeysPressed & 8) {
            sub_08071990(0x1A, 8, 0x10, 0x40, 0, 0x80, 0);
            sub_080070E8(8, 1);
            gUnk_03000BD0 = 0;
            gKeysPressed &= 0xFFF7;
        }
    } else {
        sub_08006A34();
        if (gUnk_030008E0 == 0) {
            if (gKeysPressed & 4) {
                sub_08071990(0x1D, 8, 0x10, 0x40, 0, 0x80, 0);
                if (++gUnk_03000928 > 8)
                    gUnk_03000928 = 0;
            } else if (gKeysPressed & 0x8000) {
                sub_08071990(0x1D, 8, 0x10, 0x40, 0, 0x80, 0);
                if (--gUnk_03000928 < 0)
                    gUnk_03000928 = 8;
            }
        }
        if (gUnk_03001708 & 0x200) {
            s32 v;
            sub_08071990(0x1F, 8, 0x10, 0x40, 0, 0x80, 0);
            v = gUnk_03000900[gUnk_03000928];
            if (v <= 0)
                v = gUnk_03000940[gUnk_03000928];
            gUnk_03000900[gUnk_03000928] = v - 1;
        }
        if (gUnk_03001708 & 0x100) {
            sub_08071990(0x1F, 8, 0x10, 0x40, 0, 0x80, 0);
            if (gUnk_03000900[gUnk_03000928] < gUnk_03000940[gUnk_03000928] - 1)
                gUnk_03000900[gUnk_03000928]++;
            else
                gUnk_03000900[gUnk_03000928] = 0;
        }
    }
    if (gUnk_03000928 <= 8) {
        gUnk_0300092C = *(u32 *)(gUnk_03000924 + gUnk_03000928 * 0x78 + gUnk_03000900[gUnk_03000928] * 4);
        if (gUnk_0300092C & 0x8000) {
            gUnk_0300092C = (gUnk_0300092C & ~0x8000) + gUnk_08078210->count;
            gUnk_0400000A = gUnk_03000A0C;
        } else {
            gUnk_0400000A &= 0xFFFC;
        }
        if (gUnk_0300092C > 0)
            gUnk_0300092C--;
        if (gKeysHeld & 0xF0)
            blocked |= 1;
        if (held & 0x20)
            gUnk_030008C8.x--;
        if (held & 0x10)
            gUnk_030008C8.x++;
        if (held & 0x40)
            gUnk_030008C8.y--;
        if (held & 0x80)
            gUnk_030008C8.y++;
        if (gUnk_03000004 & 8) {
            if (gKeysHeld & 0xF0)
                gUnk_03000004 |= 2;
            else
                gUnk_03000004 &= ~2;
        }
    }
    if ((u32)gUnk_0300092C < gUnk_08078210->count) {
        struct Piece *p = gUnk_08078210->tab[gUnk_0300092C];
        w = p->w;
        h = p->h;
    } else {
        u32 d = gUnk_0300092C - gUnk_08078210->count;
        if (gUnk_03000934 == 0) {
            gUnk_030008EC = sub_08038DF4(0, d, -1, gUnk_030008C8.x << 3, gUnk_030008C8.y << 3, 0);
            w = sub_08040D94(gUnk_030008EC);
            h = sub_08040DCC(gUnk_030008EC);
        } else {
            w = h = 0;
        }
    }
    if (gUnk_030008C8.x < 0) {
        if (held & 0x20)
            blocked |= 2;
        gUnk_030008C8.x = 0;
    }
    if (gUnk_030008C8.y < 0) {
        if (held & 0x40)
            blocked |= 2;
        gUnk_030008C8.y = 0;
    }
    if (gUnk_030008C8.x + w > gUnk_03001720 >> 3) {
        if (held & 0x10)
            blocked |= 2;
        gUnk_030008C8.x = (gUnk_03001720 >> 3) - w;
    }
    if (gUnk_030008C8.y + h > gUnk_0300170C >> 3) {
        if (held & 0x80)
            blocked |= 2;
        gUnk_030008C8.y = (gUnk_0300170C >> 3) - h;
    }
    if (blocked == 1)
        sub_08071990(0x17, 8, 0x10, 0x40, 0, 0x80, 0);
    else if (blocked == 3)
        gUnk_03000004 |= 2;
    if (gUnk_030008C8.x != old.x || gUnk_030008C8.y != old.y)
        changed |= 1;
    if ((u32)gUnk_0300092C >= gUnk_08078210->count) {
        u32 d = gUnk_0300092C - gUnk_08078210->count;
        if (gUnk_03000934 == 0) {
            if (gUnk_030008EC >= 0)
                sub_08039B64((u8)gUnk_030008EC);
            gUnk_030008EC = sub_08038DF4(0, d, -1, gUnk_030008C8.x << 3, gUnk_030008C8.y << 3, 0);
        }
    }
    c = &gUnk_030008C8;
    sub_08033FAC(c->x * 16 - 0xF0, c->y * 16 - 0xA0);
    gUnk_030008D0 = 0;
    if (gUnk_03000928 <= 8) {
        if ((u32)gUnk_0300092C >= gUnk_08078210->count) {
            s32 x, y;
            struct Cursor *cc = c;
            s32 yend = h + cc->y;
            s32 xend = w + cc->x;
            for (y = cc->y; y < yend; y++)
                for (x = cc->x; x < xend; x++)
                    if (((u16 *)((u8 *)gUnk_0807820C + 0x600C))[y * 64 + x] != 0)
                        goto occupied;
        } else {
            struct Piece *p = gUnk_08078210->tab[gUnk_0300092C];
            struct Part *q = sub_080064A0(p);
            struct Part *end = q + p->x18;
            for (; q < end; q++) {
                s32 ty = q->x06 + c->y;
                s32 tx = q->x04 + c->x;
                if (gUnk_0807820C->tiles[ty * 64 + tx] != 0)
                    goto occupied;
            }
        }
        ok = 1;
        if ((u32)gUnk_0300092C >= gUnk_08078210->count) {
            u32 d = gUnk_0300092C - gUnk_08078210->count;
            if (sub_08001DBC(&gUnk_030008C8, w, h, d) == 0) {
            occupied:
                ok = 0;
            }
        }
        if (gUnk_03000004 & 4) {
            if (gKeysHeld & 1)
                gUnk_03000004 |= 1;
            else
                gUnk_03000004 &= ~1;
        }
        if (held & 1) {
            if (ok == 1) {
                gUnk_030008D8 |= 1;
                sub_08071990(0x22, 8, 0x10, 0x40, 0, 0x80, 0);
                gUnk_030008D0 = 1;
                sub_08008CE4();
            } else {
                gUnk_030008D8 &= ~1;
                gUnk_03000004 |= 1;
            }
        }
        if (ok != 0 || !(gKeysHeld & 1) || (gUnk_030008D8 & 1))
            sub_0800EEC4(gUnk_030008C8.x, gUnk_030008C8.y, w, h, 0);
        else
            sub_0800EEC4(gUnk_030008C8.x, gUnk_030008C8.y, w, h, 1);
        if ((u32)gUnk_0300092C < gUnk_08078210->count) {
            struct Cursor *cc = &gUnk_030008C8;
            struct Piece *p = gUnk_08078210->tab[gUnk_0300092C];
            struct Part *q, *end;
            if (p == 0)
                goto clear;
            q = sub_080064A0(p);
            end = q + p->x18;
            for (; q < end; q++) {
                pos.y = q->x06 + cc->y;
                pos.x = q->x04 + cc->x;
                if (sub_08001F14(&pos) == 0)
                    goto clear;
            }
            gUnk_030008D8 |= 2;
        } else {
            struct Cursor *cc = &gUnk_030008C8;
            s32 i, j;
            pos2 = *cc;
            for (j = 0; j < h; j++) {
                for (i = 0; i < w; i++) {
                    pos2.x = cc->x + i;
                    pos2.y = cc->y + j;
                    if (sub_08001F14(&pos2) == 0)
                        goto clear;
                }
            }
            gUnk_030008D8 |= 2;
        }
        goto done;
    clear:
        gUnk_030008D8 &= ~2;
    done:
        if (gUnk_03001708 & 2) {
            if (gUnk_030008D8 & 2)
                gUnk_030008D0 = 2;
            if (gKeysPressed & 2) {
                changed = 0;
                if (gUnk_030008D0 == 2)
                    sub_08071990(0x1A, 8, 0x10, 0x40, 0, 0x80, 0);
                else
                    sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
            } else if (gUnk_030008D0 == 2
                       && gUnk_0807820C->tiles[gUnk_030008C8.x + gUnk_030008C8.y * 64] != 0) {
                changed = 0;
                sub_08071990(0x1A, 8, 0x10, 0x40, 0, 0x80, 0);
            }
            if ((gUnk_03001708 & 2) && !(gUnk_030008D8 & 2)) {
                sub_0800EEC4(gUnk_030008C8.x, gUnk_030008C8.y, w, h, 1);
                if (changed)
                    sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
            }
        }
    } else {
        sub_0800EEC4(0, 0, 1, 0, 1);
        if (gUnk_030008E0 != 0) {
            if (gKeysPressed & 1) {
                sub_08071990(0x22, 8, 0x10, 0x40, 0, 0x80, 0);
                gUnk_030008E0 = 0;
                gUnk_03000928 = 0;
            } else if (gKeysPressed & 2) {
                sub_08071990(0x1A, 8, 0x10, 0x40, 0, 0x80, 0);
                sub_080070E8(7, 1);
            }
        }
    }
    if ((gUnk_03000004 & 5) == 1 || (gUnk_03000004 & 0xA) == 2)
        sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
}
