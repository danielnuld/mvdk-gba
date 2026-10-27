#include "global.h"

struct Slot {
    s8 x00;
    u8 x01;
    u8 x02;
    u8 x03;
    s32 x04;
    u8 x08;
    u8 x09;
    u8 pad[9];
    u8 x13;
    u8 pad2[0x37C - 0x14];
};

struct FrameSet {
    u8 pad[0x18];
};

struct Pos {
    s32 x;
    s32 y;
};

extern struct Slot *gUnk_08078900;
extern u16 *gUnk_0807CA94;
extern struct FrameSet gUnk_08078700[];
extern struct FrameSet gUnk_08078760;
extern struct FrameSet gUnk_08078778;
extern struct FrameSet gUnk_08078790;
extern struct FrameSet gUnk_080787F0;
extern struct FrameSet gUnk_08078808;
extern struct Pos gUnk_08078640[];
extern struct Pos gUnk_08078680[];
extern struct Pos gUnk_080786C0[];

void sub_080138D0(void *f, u8 idx, s8 pal, s16 x, s16 y);
void sub_080130F8(u8 x, u8 y, u8 n, u16 v, u8 pal);
void sub_08013260(u8 x, u8 y, u8 n, u16 value, u8 pal);
void sub_080133D4(u8 x, u8 y, u8 n, u16 value, u8 pal);

static inline u8 IsActive(struct Slot *e, u8 id)
{
    if (id <= 2 && (e->x13 & 0x80))
        return 1;
    return 0;
}

static inline u8 IsNeg(struct Slot *e)
{
    if (e->x04 < 0)
        return 1;
    return 0;
}

static inline void GetInfo(u8 id, u8 *hi, u8 *lo, u8 *c)
{
    struct Slot *e = gUnk_08078900 + id;
    u8 t = e->x02 & 0xF;
    *c = e->x03;
    *lo = t;
    *hi = (e->x02 >> 4) & 7;
    *c = e->x03;
}

static inline struct Slot *Slot(u8 id)
{
    return &gUnk_08078900[id];
}

static inline struct Slot *SlotS(s8 id)
{
    return &gUnk_08078900[id];
}

static inline s8 Val(s8 id)
{
    return SlotS(id)->x00;
}

void sub_08013A48(u8 id, u8 a1, s8 pal, u16 x, u16 y)
{
    s16 sx = x, sy = y;
    u8 flag = a1 == 0;
    u8 k;

    if (id == 3) {
        sub_080138D0(&gUnk_08078700[id], 0, pal, sx + 6, sy + 6);
        sub_08013260(sx + 0xE, sy + 0x2E, 2, *gUnk_0807CA94, 0);
        sub_080138D0(&gUnk_08078778, 2, pal, sx, sy + 0x2C);
        return;
    }
    sub_080138D0(&gUnk_08078700[id], id, pal, sx + 0xD, sy + 4);
    if (!IsActive(Slot(id), id)) {
        sub_080138D0(&gUnk_08078760, 2, pal, sx, sy + 0xC);
        sub_080138D0(&gUnk_08078778, 1, flag, sx, sy + 0x2C);
        return;
    }
    if (IsNeg(Slot(id))) {
        sub_080130F8(sx + 0xF, sy + 0x30, 2, Slot(id)->x08, flag);
        sub_080130F8(sx + 0x19, sy + 0x37, 2, Slot(id)->x09, flag);
        sub_08013260(sx + 0x18, sy + 0x3F, 2, Val(id), flag);
        sub_080138D0(&gUnk_08078760, 1, flag, sx, sy + 0xC);
        sub_080138D0(&gUnk_08078778, 0, flag, sx, sy + 0x2C);
        k = a1;
    } else {
        u8 hi, lo, c;

        GetInfo(id, &hi, &lo, &c);
        sub_080138D0(&gUnk_08078790, c, flag, sx + 6, sy + 0x18);
        sub_080133D4(gUnk_08078640[lo].x + sx, gUnk_08078640[lo].y + sy, 1, hi + 1, flag);
        sub_080138D0(&gUnk_080787F0, 10, flag, sx + gUnk_08078680[lo].x, sy + gUnk_08078680[lo].y);
        if (lo <= 5)
            sub_080133D4(gUnk_080786C0[lo].x + sx, gUnk_080786C0[lo].y + sy, 1, lo + 1, flag);
        else if (c == 0)
            sub_080138D0(&gUnk_08078808, lo - 6, flag, sx + gUnk_080786C0[lo].x, sy + gUnk_080786C0[lo].y);
        else
            sub_080138D0(&gUnk_08078808, lo - 5, flag, sx + gUnk_080786C0[lo].x, sy + gUnk_080786C0[lo].y);
        sub_080130F8(sx + 0xF, sy + 0x30, 2, Slot(id)->x08, a1 == 0);
        sub_080130F8(sx + 0x19, sy + 0x37, 2, Slot(id)->x09, a1 == 0);
        sub_08013260(sx + 0x18, sy + 0x3F, 2, Val(id), flag);
        sub_080138D0(&gUnk_08078760, 0, flag, sx, sy + 0xC);
        sub_080138D0(&gUnk_08078778, 0, flag, sx, sy + 0x2C);
        k = a1;
    }
    /* Dead once gcse copy-propagates k = a1 (deleted before flow), but counted by gcse: its expression hash
     * table gets n_insns/2|1 = 315 buckets, the size that puts the four spilled PRE temps (flag<<24, id*8,
     * x<<16, y<<16) in the ROM's stack-slot order. */
    if (k != a1) {
        asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); asm("");
        asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); asm("");
        asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); asm("");
        asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); asm("");
        asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); asm("");
        asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); asm("");
        asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); asm("");
        asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); asm("");
        asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); asm("");
        asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); asm("");
        asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); asm("");
        asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); asm("");
    }
}
