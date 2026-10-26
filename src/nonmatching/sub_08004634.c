/* NONMATCHING: draft; control flow, jump table (type-0xC, 0x37 entries) and pools right, ~1300 diff lines: frame 0x30 vs 0x28, the id&0x8000 fill loop and register allocation differ */
#include "global.h"

struct XY {
    s32 x;
    s32 y;
};

struct Rec {
    u16 tile;
    u16 x02;
    s16 x;
    s16 y;
};

struct Blk {
    u8 pad_00[4];
    u8 type;
    u8 pad_05[0xA];
    u8 x0F;
    u8 pad_10[8];
    u16 count;
    u8 pad_1A[2];
    u16 off;
};

struct Cell {
    u8 pad_00[0xC];
    u16 id;
    u8 x0E : 7;
    u8 x0E7 : 1;
    u8 x0F;
};

struct Map {
    u8 pad[0x400C];
    u16 x400C[0x1000];
    u16 x600C[0x1000];
    u16 x800C[0x1000];
    u16 xA00C[0x1000];
};

extern struct Map *gUnk_0807820C;
extern u8 *gUnk_08078210;
extern u32 gUnk_030008D8;
extern u8 gUnk_03000004;
extern u8 gUnk_030008D4;
extern u8 gUnk_030008C4;
extern u8 gUnk_030019E8;
extern u8 gUnk_030019B0;
extern u8 gUnk_03001994;
extern u8 gUnk_0300199C;
extern u16 gUnk_03000E60;
extern u32 gUnk_03001A1C;
extern u8 gUnk_030008E8;
extern struct { u8 pad[0x12]; s16 x12; } gUnk_03000B90;
extern u8 gUnk_03001E38;
extern u8 gUnk_03001E3C;

void CpuSet(const void *src, void *dst, u32 control);
u8 sub_08038DF4(u32 slot, u32 type, u32 anim, u32 x, u32 y, u32 f);
s32 sub_08040D94(u8 id);
s32 sub_08040DCC(u8 id);
void sub_08040E44(u8 slot, u32 v);
void sub_0802BB80(u8 x, u8 y, u16 n);
u8 *sub_080064A0(u8 *p);
void sub_08001BA4(struct XY *xy, struct Blk *b);
void sub_08031170(struct Blk *b, s32 x, s32 y);
void sub_08031018(struct Blk *b, s32 x, s32 y);
void sub_0802D0E8(struct Blk *b, s32 x, s32 y);
void sub_0805B5DC(s32 x, s32 y, u32 f);
void sub_0805B828(s32 x, s32 y, u32 f);
void sub_08070344(s32 x, s32 y, u32 f);
void sub_08071338(s32 x, s32 y, u32 f);
void sub_080705B4(u8 x, u8 y, u16 n, u8 type, u32 f);
void sub_08005EE4(void);
void sub_08031714(void);

#define TAB(n) (((struct Blk **)(gUnk_08078210 + 0x108))[n])
#define CELL(i) ((struct Cell *)((u8 *)gUnk_0807820C + (i) * 4))

#define POS(dst, x, y) \
    *(u16 *)((u8 *)(dst) + (((((y) >> 5) << (gUnk_030008E8 + 5)) + ((y) & 0x1F)) * 0x20 + ((x) >> 5) * 0x400 + ((x) & 0x1F)) * 2)

void sub_08004634(u32 arg)
{
    u16 v0, v1, v2, v3;
    struct XY xy;
    struct XY *pxy;
    u32 first;
    s32 i;

    first = 0;
    gUnk_030008D8 = first;
    gUnk_03000004 = first;
    gUnk_030008D4 = 1;
    gUnk_030008C4 = 0x1E;
    gUnk_030019E8 = first;
    gUnk_030019B0 = first;
    gUnk_03001994 = first;
    gUnk_0300199C = first;
    v0 = gUnk_03000E60;
    CpuSet(&v0, gUnk_0807820C->x800C, 0x01001000);
    v1 = gUnk_03000E60;
    CpuSet(&v1, gUnk_0807820C->xA00C, 0x01001000);
    v2 = first;
    CpuSet(&v2, gUnk_0807820C->x400C, 0x01001000);
    v3 = first;
    CpuSet(&v3, gUnk_0807820C->x600C, 0x01001000);

    pxy = &xy;
    for (i = 0; i <= 0xFFF; i++) {
        struct Cell *c = CELL(i);
        u32 id = c->id;
        struct Blk *b;
        struct Rec *r, *end;

        if (id == 0)
            continue;
        xy.x = c->x0E;
        pxy->y = c->x0F;
        if (c->x0E7 != 0)
            gUnk_03001A1C |= 0x08000000;
        else
            gUnk_03001A1C &= 0xF7FFFFFF;
        if (id & 0x8000) {
            u32 k, hi;
            s32 x, y, xe, ye;
            u16 t;

            id &= 0x7FFF;
            t = id - 1;
            k = (u16)(t & 0x7F);
            hi = (u8)(t >> 7);
            if (arg != 0) {
                if (hi != 0) {
                    k = sub_08038DF4(0xFF, hi, -1, (u16)(xy.x * 8), (u16)(pxy->y * 8), 0);
                } else {
                    if (first == 0) {
                        k = 0;
                        first = 1;
                    } else {
                        k = 0x14;
                    }
                    sub_08038DF4(k, hi, -1, (u16)(xy.x * 8), (u16)(pxy->y * 8), 0);
                }
            } else {
                sub_08038DF4(k, hi, -1, (u16)(xy.x * 8), (u16)(pxy->y * 8), arg);
            }
            x = xy.x;
            y = xy.y;
            xe = sub_08040D94(k) + x;
            ye = sub_08040DCC(k) + y;
            for (; y < ye; y++) {
                s32 xx;

                for (xx = x; xx < xe; xx++)
                    gUnk_0807820C->x600C[y * 64 + xx] = i + 1;
            }
            gUnk_03001A1C &= 0xF7FFFFFF;
            continue;
        }
        b = TAB(id - 1);
        if (b->type == 0x23 && arg != 0)
            sub_0802BB80(xy.x, pxy->y, i + 1);
        r = (struct Rec *)((u8 *)b + (b->off + 0x20));
        end = r + b->count;
        for (; r < end; r++)
            POS(gUnk_0807820C->x800C, r->x + xy.x, r->y + xy.y) = r->tile;
        {
            s32 x = xy.x;
            s32 y = xy.y;
            u16 n = i + 1;

            r = (struct Rec *)sub_080064A0((u8 *)b);
            end = r + b->count;
            for (; r < end; r++)
                gUnk_0807820C->x600C[(r->y + y) * 64 + (r->x + x)] = n;
        }
        sub_08001BA4(&xy, b);
    }

    if (arg == 0)
        goto out;

    for (i = 0; i <= 0xFFF; i++) {
        struct Cell *c = CELL(i);
        u32 id = c->id;
        struct Blk *b;

        if (id == 0 || (id & 0x8000))
            continue;
        b = TAB(id - 1);
        xy.x = c->x0E;
        pxy = &xy;
        pxy->y = c->x0F;
        switch (b->type) {
        case 0x0C: {
            u8 k = sub_08038DF4(0x14, 0x97, 0, (u16)(xy.x * 8 + 4), (u16)(pxy->y * 8), (u32)&CELL(i)->id);
            if ((s32)k >= 0)
                sub_08040E44(k, 0x08004631);
            break;
        }
        case 0x42:
            sub_08031170(b, xy.x, pxy->y);
            break;
        case 0x0E:
            if (CELL(i)->x0E7)
                sub_08038DF4(0x14, 0x67, 1, (u16)(xy.x * 8 - 8), (u16)(pxy->y * 8), 0);
            else
                sub_08038DF4(0x14, 0x67, 0, (u16)(xy.x * 8 + 8), (u16)(pxy->y * 8), 0);
            break;
        case 0x26:
            gUnk_030019E8++;
            sub_0805B5DC(xy.x, xy.y, CELL(i)->x0E7);
            if (gUnk_03000B90.x12 == 2) {
                s32 x = xy.x;
                s32 y = pxy->y;
                s32 yy, xx;
                u16 t = 2;

                for (yy = y; yy <= y; yy++)
                    for (xx = x; xx < x + 2; xx++)
                        gUnk_0807820C->x400C[yy * 64 + xx] = t;
                if (t > 4)
                    t = 0xE;
                for (; yy < y + 2; yy++)
                    for (xx = x; xx < x + 2; xx++)
                        gUnk_0807820C->x400C[yy * 64 + xx] = t;
            }
            break;
        case 0x37:
            gUnk_030019B0++;
            sub_0805B828(xy.x, xy.y, CELL(i)->x0E7);
            break;
        case 0x36:
            gUnk_03001994++;
            sub_08070344(xy.x, xy.y, CELL(i)->x0E7);
            break;
        case 0x25:
            sub_08031018(b, xy.x, pxy->y);
            break;
        case 0x2B:
            sub_0802D0E8(b, xy.x, pxy->y);
            break;
        case 0x16:
            if (b->x0F == 0) {
                s16 s = gUnk_03000B90.x12;

                if (s == 0)
                    sub_08038DF4(0x14, 0xA3, -1, (u16)(xy.x * 8 + 4), (u16)(pxy->y * 8), b->x0F);
                else if ((u16)(s - 4) <= 1) {
                    if (CELL(i)->x0E7)
                        sub_08038DF4(0x14, 0xBF, 1, (u16)(xy.x * 8), (u16)(pxy->y * 8), b->x0F);
                    else
                        sub_08038DF4(0x14, 0xBF, 0, (u16)(xy.x * 8), (u16)(pxy->y * 8), b->x0F);
                } else if (s == 2) {
                    if (CELL(i)->x0E7)
                        sub_08038DF4(0x14, 0x98, 1, (u16)(xy.x * 8), (u16)(pxy->y * 8), b->x0F);
                    else
                        sub_08038DF4(0x14, 0x98, 0, (u16)(xy.x * 8), (u16)(pxy->y * 8), b->x0F);
                } else {
                    sub_08038DF4(0x14, 0x9A, -1, (u16)(xy.x * 8), (u16)(pxy->y * 8), b->x0F);
                }
            }
            break;
        case 0x22:
            if (b->x0F == 0) {
                if (gUnk_03000B90.x12 == 1)
                    sub_08038DF4(0x14, 0xA2, -1, (u16)(xy.x * 8), (u16)(pxy->y * 8), b->x0F);
                else
                    sub_08038DF4(0x14, 0x98, -1, (u16)(xy.x * 8), (u16)(pxy->y * 8), b->x0F);
            }
            break;
        case 0x27:
            if (CELL(i)->x0E7)
                sub_08038DF4(0x14, 0xA9, 0, (u16)(xy.x * 8), (u16)(pxy->y * 8), 0);
            else
                sub_08038DF4(0x14, 0xA9, 1, (u16)(xy.x * 8), (u16)(pxy->y * 8), 0);
            break;
        case 0x32:
            gUnk_03001E38 = 0;
            if (CELL(i)->x0E7)
                gUnk_03001E3C = 2;
            else
                gUnk_03001E3C = 1;
            sub_08038DF4(0x14, 0xB8, 0, (u16)(xy.x * 8), (u16)(pxy->y * 8), 0);
            break;
        case 0x33:
            gUnk_03001E38 = 1;
            if (CELL(i)->x0E7)
                gUnk_03001E3C = 0x10;
            else
                gUnk_03001E3C = 0x20;
            sub_08038DF4(0x14, 0xB8, 0, (u16)(xy.x * 8), (u16)(pxy->y * 8), 0);
            break;
        case 0x34:
            gUnk_03001E38 = 2;
            gUnk_03001E3C = 0x22;
            sub_08038DF4(0x14, 0xB8, 0, (u16)(xy.x * 8 - 3), (u16)(pxy->y * 8), 0);
            break;
        case 0x35:
            gUnk_03001E38 = 3;
            gUnk_03001E3C = 0x21;
            sub_08038DF4(0x14, 0xB8, 0, (u16)(xy.x * 8 + 3), (u16)(pxy->y * 8), 0);
            break;
        default:
            if ((u8)(b->type - 0x3D) <= 4) {
                gUnk_0300199C++;
                sub_08071338(xy.x, xy.y, CELL(i)->x0E7);
                sub_080705B4(xy.x, pxy->y, i + 1, b->type, CELL(i)->x0E7);
            }
            break;
        }
    }
out:
    sub_08005EE4();
    sub_08031714();
}
