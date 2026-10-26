#include "global.h"

struct FxFrame {
    u8 x00;
    u8 dur;
    u8 pad[0x22];
};

struct FxDesc {
    u8 pad_00[4];
    union {
        u32 pos;
        struct {
            s16 x;
            s16 y;
        } p;
    } u;
    u8 pad_08[8];
    struct FxFrame *frames;
    u8 pad_14[8];
    u8 count;
    u8 pad_1d;
    u16 flags;
    u8 pad_20[12];
};

struct Fx {
    struct FxDesc *desc;
    u8 frame;
    u8 timer;
    u8 x06;
    u8 flags;
    u16 x08;
    u8 pad_0a[2];
    s32 x;
    s32 y;
};

extern u16 gUnk_03000740;
extern u16 gUnk_03000742;
extern u16 gUnk_03000744;
extern u16 gUnk_03000746;
extern u16 gUnk_03000748;
extern u16 gUnk_0300074A;
extern u16 gUnk_0300074C;
extern u8 gUnk_03001B90;
extern u16 gUnk_030012A0;
extern u16 gUnk_03001710;
extern u16 gUnk_03001724;
extern u16 gUnk_030012F4;
extern s32 gUnk_03000754;
extern struct Fx gUnk_03000760[];
extern struct FxDesc gUnk_08669A80[];

void sub_08029E14(void);
void sub_08071E14(u32 a);
void sub_0806F490(void);

s8 sub_0806F548(u16 a, u16 b, u8 c);
#define spawn ((s8 (*)(s32, s32, s32))sub_0806F548)

s8 sub_0806F548(u16 a, u16 b, u8 c)
{
    struct Fx *o;
    struct FxDesc *d;
    u32 pos;
    if (c & 8) {
        *(volatile u16 *)0x04000000 = gUnk_03000740 | 0x8000;
        sub_08029E14();
        gUnk_03001B90 = 3;
        gUnk_030012A0 = gUnk_0300074A;
        gUnk_03001710 = gUnk_0300074C;
        gUnk_03001724 = gUnk_03000746;
        gUnk_030012F4 = gUnk_03000748;
        return -1;
    }
    if ((s16)a >= 0) {
        o = &gUnk_03000760[(s16)a];
        if (c & 4) {
            o->flags = 0;
            o->frame = 0;
            o->x06 = 0;
            o->x08 = 0;
            o->timer = 0;
            return -1;
        }
    } else {
        s16 i;
        for (i = 0; i < 8; i++) {
            if (!(gUnk_03000760[i].flags & 0x10)) {
                a = i;
                o = &gUnk_03000760[(s16)a];
                o->flags |= 0x10;
                break;
            }
        }
        if (i == 8)
            return -1;
    }
    o->flags |= 0x10;
    o->desc = &gUnk_08669A80[(s16)b];
    if (o->desc->flags & 0x400) {
        sub_08071E14(0x8A);
        gUnk_03000754 = -1;
    }
    if (!(c & 1))
        o->frame = 0;
    o->x06 = 0;
    o->x08 = 0;
    o->timer = o->desc->frames[0].dur;
    pos = o->desc->u.pos;
    d = o->desc;
    if (pos != 0) {
        o->x = d->u.p.x << 8;
        o->y = d->u.p.y << 8;
    } else {
        o->x &= 0xFFFFFF00;
        o->y &= 0xFFFFFF00;
    }
    if (d->flags & 0x200)
        sub_0806F490();
    if (c & 2) {
        s8 k;
        k = spawn(-1, 0xC, 0);
        gUnk_03000760[k].x = o->x;
        gUnk_03000760[k].y = o->y;
        k = spawn(-1, 0xD, 0);
        gUnk_03000760[k].x = o->x;
        gUnk_03000760[k].y = o->y;
        k = spawn(-1, 0xE, 0);
        gUnk_03000760[k].x = o->x;
        gUnk_03000760[k].y = o->y;
        k = spawn(-1, 0xF, 0);
        gUnk_03000760[k].x = o->x - 0xC00;
        gUnk_03000760[k].y = o->y + 0xC00;
        k = spawn(-1, 0x10, 0);
        gUnk_03000760[k].x = o->x + 0x1C00;
        gUnk_03000760[k].y = o->y + 0xC00;
    }
    return a;
}
