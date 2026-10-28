/* NONMATCHING: registers (18 diff lines, was 202). Round 10: `gUnk_03001724 = gUnk_030012F4 = 0;` (chained, ROM pool
 * order) and the n/base locals for the 0x5F00 entry too. Left: in the a == 2 loop ROM i=r4, i*20=r5, BC8 copy=r6,
 * pe=r7 (ours 7/4/5/6): t1 is local-allocated to r4 in the last arm, so i (shared with t0) loses r4; in the last arm
 * ROM t0/t1/table/pe = r4/r5/r6/r7. No effect or worse: do-while around pe->x3E = i / the i == 5 test / pe sets,
 * separate block-scoped t0/t1 (and pe) in the last arm (212-262), a for-loop i*20 counter, &D8[D0] forms.
 * Earlier: block-scoped e per use; one function-scope pe shared by the a == 2 loop and the last arm.
 * Round 12 (182 -> 18): t0 its own variable (i stays in the a == 2 loop only: loop alloc as in the ROM), made global
 * and top priority by `do { asm("" :: "r"(t0)); } while (0);` after the 2nd spawn (it should die at the 1st call:
 * ROM reuses r4 as scratch in block 2); `&gUnk_030001D8[gUnk_030001D0]` (base + off) in the last arm and the
 * 0x26/0x27 calls; `gUnk_030001DC = pe = ...`; n/base locals for the x38 += entry. Left: block 2 of the last arm
 * starts with a copy `adds r1, r5, #0` (the call arg) used by the first lsls, the second operand using t1 (r5); not an inline
 * parameter copy (spawn() inline, k = idx, struct Tile *t: same code); plus reload round-robin fallout (r4 vs r0).
 * Round 13: the leftover is CSE: expand_mult copies idx (454 = t1) before the lsls and ROM keeps that copy (r1, then reused as the call arg by reload_cse), ours folds it into t1. A `register s32 t1 asm("r5")` pin keeps it (6 lines, but then the add uses the copy too). Moving the t0 asm right after the 1st spawn frees r4 as in the ROM (30: the copy is then the only difference). No effect: dead &t1, idx++/idx = idx in the inline, `s32 k = t1` / asm copies, u32 idx/t1, a tb[0]/tb[1] pointer load.
 */
#include "player.h"

struct Ent {
    u32 x00;
    u8 pad04[0x14];
    struct OamData oam;
    u32 x20;
    u32 x24;
    s32 x28;
    s32 x2C;
    s32 x30;
    s32 x34;
    s16 x38;
    s16 x3A;
    s16 x3C;
    s16 x3E;
    s16 x40;
    s16 x42;
    u32 x44;
};

struct Tile {
    u8 pad_00[4];
    s16 x04;
    s16 x06;
    u8 pad_08[0x20];
};

extern s32 gUnk_030001D0;
extern struct Ent *gUnk_030001D8;
extern struct Ent *gUnk_030001DC;
extern s32 gUnk_030001E0;
extern u8 gUnk_03001BC8;
extern u8 gUnk_03000DF4;
extern u8 gUnk_03001BA0;
extern s32 gUnk_03000C18;
extern s8 gUnk_03000B80;
extern s32 gUnk_080769B0[];
extern struct Tile gUnk_0807CB68[];
extern u16 gUnk_03001724;
extern u16 gUnk_030012F4;

void *sub_08034854(u32 size);
void CpuSet(const void *src, void *dst, u32 control);
void sub_0802FCDC(struct Ent *e, s32 a, s32 b, s32 c);
void sub_080302FC(void);
void sub_08030264(void);
void sub_08030058(u32 a, u32 b);
void sub_0802FF30(void);
void sub_080300CC(s32 flag);

static inline void spawn(struct Ent *pe, s32 idx)
{
    pe->x20 = (gUnk_0807CB68[idx].x04 - 0xF0) << 8;
    pe->x24 = gUnk_0807CB68[idx].x06 << 8;
    sub_0802FCDC(pe, idx, 0, 0);
    pe->oam.x = (u16)(pe->x28 >> 8);
    pe->oam.y = pe->x2C >> 8;
}

void sub_08030408(s32 a)
{
    u16 z;
    u16 *zp;
    s32 i;
    s32 t0;
    s32 t1;
    struct Ent *pe;

    gUnk_030001D0 = 0;
    gUnk_030001DC = 0;
    gUnk_030001D8 = sub_08034854(0x870);
    zp = &z;
    *zp = 0;
    CpuSet(zp, gUnk_030001D8, 0x01000438);
    {
    s32 n = gUnk_030001D0;
    u32 base = (u32)gUnk_030001D8;
    struct Ent *e = (struct Ent *)(n * 0x48 + base);
    e->x20 = 0;
    e->x24 = 0x400;
    switch (a) {
    case 0:
    default:
        sub_0802FCDC(e, 0x22, -1, 0);
        break;
    case 2:
        sub_0802FCDC(e, 0x23, -1, 0);
        break;
    case 3:
        sub_0802FCDC(e, 0x24, -1, 0);
        break;
    }
    }
    {
    struct Ent *e = ((struct Ent *)(gUnk_030001D0 * 0x48 + (u32)gUnk_030001D8));
    e->oam.x = (u16)(e->x28 >> 8);
    e->oam.y = e->x2C >> 8;
    gUnk_030001D0++;
    }
    sub_080302FC();
    sub_08030264();
    if ((u32)a <= 1) {
        if (a == 0) {
            gUnk_03001BC8 = gUnk_03000DF4 + 1;
        } else {
            gUnk_03001BC8 = 0;
        }
        sub_08030058(0x1F, 0x13);
        if (gUnk_03000B80 == 1 && gUnk_03001BC8 == 6) {
            {
            s32 n = gUnk_030001D0;
            u32 base = (u32)gUnk_030001D8;
            struct Ent *e = (struct Ent *)(n * 0x48 + base) - 1;
            e->x38 = gUnk_03001BC8 * 20 + 0x1E;
            gUnk_03000C18 = e->x38 + 0x64;
            }
        } else {
            gUnk_03000C18 = 0x64;
        }
        sub_0802FF30();
        {
        s32 n = gUnk_030001D0;
        u32 base = (u32)gUnk_030001D8;
        struct Ent *e = (struct Ent *)(n * 0x48 + base);
        e->x20 = 0x5F00;
        e->x24 = 0x300;
        sub_0802FCDC(e, 0x25, -1, 0);
        }
        {
        struct Ent *e = ((struct Ent *)(gUnk_030001D0 * 0x48 + (u32)gUnk_030001D8));
        e->oam.x = e->x28 >> 8;
        e->oam.y = e->x2C >> 8;
        gUnk_030001D0++;
        }
    } else if (a == 2) {
        gUnk_03001BC8 = gUnk_03001BA0;
        sub_08030058(0x20, 0x13);
        (((struct Ent *)(gUnk_030001D0 * 0x48 + (u32)gUnk_030001D8)) - 1)->x38 = gUnk_03001BC8 * 20 + 0x8C;
        gUnk_030001E0 = gUnk_030001D0;
        for (i = 0; i < gUnk_03001BC8; i++) {
            pe = &gUnk_030001D8[i + gUnk_030001D0];
            pe->x3E = i;
            sub_0802FCDC(pe, 7, -1, gUnk_03001BC8);
            pe->x38 += i * 20;
            pe->oam.x = pe->x28 >> 8;
            pe->oam.y = pe->x2C >> 8;
            pe->x42 = 1000;
            if (i == 5) {
                pe->x42 = 0x1388;
            }
        }
        gUnk_030001D0 += gUnk_03001BC8;
        gUnk_03000C18 = gUnk_03001BC8 * 20 + 0xF0;
        sub_0802FCDC((&gUnk_030001D8[gUnk_030001D0]), 0x26, -1, 0);
        {
        struct Ent *e = ((struct Ent *)(gUnk_030001D0 * 0x48 + (u32)gUnk_030001D8));
        gUnk_030001D0++;
        e->oam.x = (u16)(e->x28 >> 8);
        e->oam.y = e->x2C >> 8;
        sub_0802FCDC((&gUnk_030001D8[gUnk_030001D0]), 0x27, -1, 0);
        }
        {
        s32 n = gUnk_030001D0;
        u32 base = (u32)gUnk_030001D8;
        struct Ent *e = (struct Ent *)(n * 0x48 + base);
        e->x38 += gUnk_03001BC8 * 20;
        gUnk_030001D0++;
        e->oam.x = (u16)(e->x28 >> 8);
        e->oam.y = e->x2C >> 8;
        }
    } else {


        t0 = gUnk_080769B0[0];

        t1 = gUnk_080769B0[1];

        pe = &gUnk_030001D8[gUnk_030001D0];

        gUnk_030001D0++;

        spawn(pe, t0);

        pe = &gUnk_030001D8[gUnk_030001D0];

        gUnk_030001D0++;

        spawn(pe, t1);
        do { asm("" :: "r"(t0)); } while (0);
        {
        gUnk_030001DC = pe = &gUnk_030001D8[gUnk_030001D0];

        gUnk_030001D0++;

        sub_0802FCDC(pe, 0x19, -1, 0);

        pe->x38 = 0x32;

        }
    }
    gUnk_03001724 = gUnk_030012F4 = 0;
    sub_080300CC(0);
}
