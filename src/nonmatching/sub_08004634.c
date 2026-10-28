/* NONMATCHING: structure now follows the ROM (structural diff, registers normalised: 962 -> 375 lines): fills via a
 * block-scoped volatile u16 macro, u32 bitfields for the cell flags (lsrs #7 tests), put() inline for the 0x800C paint,
 * q = &xy set between the flag read and its test, (u16)q->x * 8 args (ldrh) in the 0x8000 path, an explicit kk++ index
 * in the 0x600C rect fill, s16 k for the 0x0C spawn, literal 0 last args (CSE reuses the tested x0F register), xy.x*8+0x10.
 * Left: register allocation - the ROM spills pxy to sp+0x20 and shares sp+0x24 between loops (frame 0x28), ours keeps
 * pxy in r9 and spills more (frame 0x34); the raw fulldiff stays large because the jump table/pools shift.
 * Round 17: block-scoped i and pxy in the second loop (own pseudos): register-normalised diff (scratch nd.py, regs and
 * immediates normalised) 657 -> 441, frame 0x34 -> 0x30 (raw fulldiff 1411 -> 1765 only from pool/jump-table offsets).
 * Now pxy is REG_EQUIV (single set) and rematerialised as sp+0x14 stores, while the ROM keeps it in slot sp+0x20 and
 * reloads it (ldr r7, [sp, #0x20]; str r0, [r7, #4]), and q is coalesced with it (ROM: fresh add r7, sp, #0x10);
 * also i r8/n sl (ROM i sl, n sb). Tried: volatile pxy (497), pxy shared by both loops + local i in loop 2 (613),
 * block-local i/pxy for loop 1 too (441, same).
 * Round 18 (normalised 441 -> 392, raw 1765 -> 1796 from pool shifts): `asm("" : "+r"(pxy))` after `pxy = &xy`
 * in the second loop: pxy is no longer REG_EQUIV (sp + k) and is spilled/reloaded as a real pseudo (ROM
 * `ldr r7, [sp, #0x20]; str r0, [r7, #4]`). The same asm in the first loop (pxy function-scope or block-scoped,
 * before the id test) is worse (403-431): loop 1 still rematerialises `add R, sp, #` there.
 * Round 19 (normalised 392 -> 390): `q = pxy` instead of `q = &xy` in the first loop (q shares the pointer pseudo's
 * value). Tried: block-scoped pxy + asm("" : "+r"(pxy)) in loop 1 (450), asm("" : "+r"(q)) after q = &xy (392),
 * function-scope pxy = &xy; asm("" : "+r"(pxy)) before loop 1 (410). Note for any asm trick here: every asm("")
 * statement is estimated as 2 bytes by shorten_branches (asm_insn_count x 2), which can turn a conditional branch
 * near the 254-byte limit into a beq/b long jump (seen in sub_08005FA0); prefer plain C in branch-critical regions.
 */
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
    u32 x0E : 7; u32 x0E7 : 1; u32 x0F : 8;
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
u8 sub_08038DF4(u32 slot, u32 type, u32 anim, u16 x, u16 y, u32 f);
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

struct Tab {
    u8 pad_00[0x108];
    u32 p[1];
};
#define TAB(n) ((struct Blk *)((struct Tab *)gUnk_08078210)->p[n])
#define CELL(i) ((struct Cell *)((u8 *)gUnk_0807820C + (i) * 4))

#define POS(dst, x, y) \
    *(u16 *)((u8 *)(dst) + (((((y) >> 5) << (gUnk_030008E8 + 5)) + ((y) & 0x1F)) * 0x20 + ((x) >> 5) * 0x400 + ((x) & 0x1F)) * 2)

static inline void put(struct Blk *b, struct XY *q)
{
    struct Rec *r = (struct Rec *)((u8 *)b + (b->off + 0x20));
    struct Rec *end = r + b->count;
    for (; r < end; r++) {
        s32 y_ = r->y + q->y;
        s32 x_ = r->x + q->x;
        gUnk_0807820C->x800C[((((y_ >> 5) << (gUnk_030008E8 + 5)) + (y_ & 0x1F)) << 5) + (((x_ >> 5) << 10) + (x_ & 0x1F))] = r->tile;
    }
}

#define FILL(val, dst) { volatile u16 t = (val); CpuSet((void *)&t, dst, 0x01001000); }

void sub_08004634(u32 arg)
{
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
    FILL(gUnk_03000E60, gUnk_0807820C->x800C);
    FILL(gUnk_03000E60, gUnk_0807820C->xA00C);
    FILL(first, gUnk_0807820C->x400C);
    FILL(first, gUnk_0807820C->x600C);

    for (i = 0, pxy = &xy; i <= 0xFFF; i++) {
        struct Cell *c = CELL(i);
        u32 id = c->id;
        struct Blk *b;
        struct Rec *r, *end;
        struct XY *q;

        if (id == 0)
            continue;
        xy.x = c->x0E;
        pxy->y = c->x0F;
        {
            u32 f = c->x0E7;
            q = pxy;
            if (f != 0)
                gUnk_03001A1C |= 0x08000000;
            else
                gUnk_03001A1C &= 0xF7FFFFFF;
        }
        if (id & 0x8000) {
            u32 k, hi;
            s32 x, y, xe, ye;
            u16 t;

            id &= 0x7FFF;
            t = id - 1;
            k = t & 0x7F;
            hi = (t >> 7) & 0xFF;
            if (arg != 0) {
                if (hi != 0) {
                    k = sub_08038DF4(0xFF, hi, -1, (u16)q->x * 8, (u16)pxy->y * 8, 0);
                } else {
                    if (first == 0) {
                        k = 0;
                        first = 1;
                    } else {
                        k = 0x14;
                    }
                    sub_08038DF4(k, hi, -1, (u16)q->x * 8, (u16)pxy->y * 8, 0);
                }
            } else {
                sub_08038DF4(k, hi, -1, (u16)q->x * 8, (u16)pxy->y * 8, arg);
            }
            x = xy.x;
            y = q->y;
            xe = sub_08040D94(k) + x;
            ye = sub_08040DCC(k) + y;
            for (; y < ye; y++) {
                s32 xx;
                s32 kk = y * 64 + x;

                for (xx = x; xx < xe; xx++)
                    gUnk_0807820C->x600C[kk++] = i + 1;
            }
            gUnk_03001A1C &= 0xF7FFFFFF;
            continue;
        }
        b = TAB(id - 1);
        if (b->type == 0x23 && arg != 0)
            sub_0802BB80(q->x, pxy->y, i + 1);
        put(b, q);
        {
            s32 x = xy.x;
            s32 y = q->y;
            s32 n = i + 1;

            r = (struct Rec *)sub_080064A0((u8 *)b);
            end = r + b->count;
            for (; r < end; r++)
                gUnk_0807820C->x600C[(r->y + y) * 64 + (r->x + x)] = n;
        }
        sub_08001BA4(q, b);
    }

    if (arg == 0)
        goto out;

    {
    s32 i;
    for (i = 0; i <= 0xFFF; i++) {
        struct Cell *c = CELL(i);
        u32 id = c->id;
        struct Blk *b;
        struct XY *pxy;

        if (id == 0 || (id & 0x8000))
            continue;
        b = TAB(id - 1);
        xy.x = c->x0E;
        pxy = &xy;
        asm("" : "+r"(pxy));
        pxy->y = c->x0F;
        switch (b->type) {
        case 0x0C: {
            s16 k = sub_08038DF4(0x14, 0x97, 0, xy.x * 8 + 0x10, pxy->y * 8, (u32)&CELL(i)->id);
            if ((s32)k >= 0)
                sub_08040E44(k, 0x08004631);
            break;
        }
        case 0x42:
            sub_08031170(b, xy.x, pxy->y);
            break;
        case 0x0E:
            if (CELL(i)->x0E7)
                sub_08038DF4(0x14, 0x67, 1, xy.x * 8 - 8, pxy->y * 8, 0);
            else
                sub_08038DF4(0x14, 0x67, 0, xy.x * 8 + 8, pxy->y * 8, 0);
            break;
        case 0x26:
            gUnk_030019E8++;
            sub_0805B5DC(xy.x, xy.y, CELL(i)->x0E7);
            if (gUnk_03000B90.x12 == 2) {
                s32 x = xy.x;
                s32 y = pxy->y;
                s32 xe = x + 2;
                s32 ye = y + 2;
                s32 yy, xx;
                u16 t = 2;

                for (yy = y; yy <= y; yy++)
                    for (xx = x; xx < xe; xx++)
                        gUnk_0807820C->x400C[yy * 64 + xx] = t;
                if (t > 4)
                    t = 0xE;
                for (; yy < ye; yy++)
                    for (xx = x; xx < xe; xx++)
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
                if (gUnk_03000B90.x12 == 0)
                    sub_08038DF4(0x14, 0xA3, -1, xy.x * 8 + 4, pxy->y * 8, 0);
                else if ((u16)(*(u16 *)&gUnk_03000B90.x12 - 4) <= 1) {
                    if (CELL(i)->x0E7)
                        sub_08038DF4(0x14, 0xBF, 1, xy.x * 8, pxy->y * 8, 0);
                    else
                        sub_08038DF4(0x14, 0xBF, 0, xy.x * 8, pxy->y * 8, 0);
                } else if (gUnk_03000B90.x12 == 2) {
                    if (CELL(i)->x0E7)
                        sub_08038DF4(0x14, 0x98, 1, xy.x * 8, pxy->y * 8, 0);
                    else
                        sub_08038DF4(0x14, 0x98, 0, xy.x * 8, pxy->y * 8, 0);
                } else {
                    sub_08038DF4(0x14, 0x9A, -1, xy.x * 8, pxy->y * 8, 0);
                }
            }
            break;
        case 0x22:
            if (b->x0F == 0) {
                if (gUnk_03000B90.x12 == 1)
                    sub_08038DF4(0x14, 0xA2, -1, xy.x * 8, pxy->y * 8, 0);
                else
                    sub_08038DF4(0x14, 0x98, -1, xy.x * 8, pxy->y * 8, 0);
            }
            break;
        case 0x27:
            if (CELL(i)->x0E7)
                sub_08038DF4(0x14, 0xA9, 0, xy.x * 8, pxy->y * 8, 0);
            else
                sub_08038DF4(0x14, 0xA9, 1, xy.x * 8, pxy->y * 8, 0);
            break;
        case 0x32:
            gUnk_03001E38 = 0;
            if (CELL(i)->x0E7)
                gUnk_03001E3C = 2;
            else
                gUnk_03001E3C = 1;
            sub_08038DF4(0x14, 0xB8, 0, xy.x * 8, pxy->y * 8, 0);
            break;
        case 0x33:
            gUnk_03001E38 = 1;
            if (CELL(i)->x0E7)
                gUnk_03001E3C = 0x10;
            else
                gUnk_03001E3C = 0x20;
            sub_08038DF4(0x14, 0xB8, 0, xy.x * 8, pxy->y * 8, 0);
            break;
        case 0x34:
            gUnk_03001E38 = 2;
            gUnk_03001E3C = 0x22;
            sub_08038DF4(0x14, 0xB8, 0, xy.x * 8 - 3, pxy->y * 8, 0);
            break;
        case 0x35:
            gUnk_03001E38 = 3;
            gUnk_03001E3C = 0x21;
            sub_08038DF4(0x14, 0xB8, 0, xy.x * 8 + 3, pxy->y * 8, 0);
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
    }
out:
    sub_08005EE4();
    sub_08031714();
}
