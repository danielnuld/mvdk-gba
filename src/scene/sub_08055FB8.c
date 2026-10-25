#include "global.h"

struct Slot {
    s32 x00, x04;
    u16 x08, x0A, x0C, x0E;
    u8 x10, x11;
    u16 x12;
};

struct Frame {
    u8 x00;
    u8 x01;
    s8 x02;
    s8 x03;
    u8 pad04[4];
    u32 x08;
    u8 pad0C[0x18];
};

struct Pos {
    u8 pad[0x10];
    s32 x10, x14;
    u8 pad18[8];
    s32 x20;
};

struct Ent {
    u32 pad00, pad04;
    struct Frame *x08;
    u16 x0C;
    u8 pad0E[0xA];
    s32 x18, x1C, x20, x24;
    u16 x28;
    u16 pad2A;
    s32 *x2C;
    s32 *x30;
    u16 x34, x36;
    u16 pad38;
    u16 x3A;
    u32 x3C;
    u8 pad40[8];
    u32 x48;
    u32 x4C;
};

extern u32 gUnk_03001BE8;
extern struct Slot *gUnk_03001C18;
extern struct Pos *gUnk_030019AC;
extern struct Pos *gUnk_03001960;
extern struct Pos *gUnk_03001998;
extern u16 gUnk_03001724;
extern u16 gUnk_030012F4;

void sub_08055E6C(struct Ent *o);

#define S gUnk_03001C18[o->x0C]

#define CLAMP(cur, v, lim)                                                  \
    if ((v > 0 && cur + v <= lim) || (v < 0 && cur + v >= lim))            \
        cur += v;                                                           \
    else                                                                    \
        cur = lim;

void sub_08055FB8(struct Ent *o)
{
    u32 f;

    if (gUnk_03001BE8 < o->x48)
        return;
    if (gUnk_03001BE8 >= o->x4C)
        return;
    if (gUnk_03001BE8 == o->x48)
        sub_08055E6C(o);
    if ((o->x3C & 2) == 0) {
        if (S.x0C == o->x08[S.x0E].x01) {
            S.x0C = 0;
            if (S.x0E < o->x3A - 1)
                S.x0E++;
            else if (o->x08[S.x0E].x08 & 4)
                S.x0E = 0;
        }
        S.x0C++;
    }
    f = o->x3C;
    if (f & 4) {
        if (f & 8) {
            u16 i = o->x0C;
            s32 vx = o->x20;
            s32 vy;
            s32 ty;
            CLAMP(S.x00, vx, o->x18 + gUnk_030019AC->x10)
            i = o->x0C;
            vy = o->x24;
            ty = o->x1C;
            CLAMP(S.x04, vy, ty + gUnk_030019AC->x14)
        } else if (f & 0x10) {
            u16 i = o->x0C;
            s32 vx = o->x20;
            s32 tx = o->x18;
            s32 vy;
            s32 ty;
            CLAMP(S.x00, vx, tx + gUnk_03001960->x10)
            i = o->x0C;
            vy = o->x24;
            ty = o->x1C;
            CLAMP(S.x04, vy, ty + gUnk_03001960->x14)
        } else if (f & 0x20) {
            u16 i = o->x0C;
            s32 vx = o->x20;
            s32 tx = o->x18;
            s32 vy;
            s32 ty;
            if ((vx > 0 && S.x00 + vx <= tx + gUnk_03001998->x10) || (vx < 0 && S.x00 + vx >= tx + gUnk_03001998->x10))
                S.x00 += vx;
            else
                S.x00 = tx + gUnk_03001998->x20;
            i = o->x0C;
            vy = o->x24;
            ty = o->x1C;
            CLAMP(S.x04, vy, ty + gUnk_03001998->x14 - 0x20)
        } else {
            u16 i = o->x0C;
            s32 vx = o->x20;
            s32 tx = o->x18;
            s32 vy;
            s32 ty;
            CLAMP(S.x00, vx, tx)
            i = o->x0C;
            vy = o->x24;
            ty = o->x1C;
            CLAMP(S.x04, vy, ty)
            }
    } else if (f & 0x300) {
        {
            if (S.x12 < o->x28) {
                S.x00 += o->x2C[S.x12];
                S.x04 -= o->x30[S.x12];
                S.x12++;
            } else if (f & 0x200) {
                S.x00 += *(o->x2C + o->x28 - 1);
                S.x04 -= *(o->x30 + o->x28 - 1);
            }
        }
    }
    if (o->x3C & 1)
        S.x08 = (S.x00 >> 8) - o->x08[S.x0E].x02;
    else
        S.x08 = (S.x00 >> 8) + o->x08[S.x0E].x02;
    S.x0A = (S.x04 >> 8) + o->x08[S.x0E].x03;
    if (o->x3C & 0x40) {
        S.x08 += gUnk_03001724;
        S.x0A += gUnk_030012F4;
    }
    {
        s32 sx = *(s16 *)&S.x08 - *(s16 *)&gUnk_03001724;
        s32 sy;
        if (sx > 0xF0 || sx + o->x34 <= 0 || (sy = *(s16 *)&S.x0A - *(s16 *)&gUnk_030012F4, sy > 0xA0)
            || sy + o->x36 <= 0)
            S.x11 = 0;
        else
            S.x11 = 1;
    }
}
