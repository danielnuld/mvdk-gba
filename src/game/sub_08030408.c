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

static inline void spawn2(struct Ent *pe, s32 idx)
{
    s32 c = idx;
    struct Tile *t;
    asm("" : "=r"(c) : "0"(c));
    t = (struct Tile *)((((c << 2) + idx) << 3) + (u32)gUnk_0807CB68);
    pe->x20 = (t->x04 - 0xF0) << 8;
    pe->x24 = t->x06 << 8;
    sub_0802FCDC(pe, c, 0, 0);
    pe->oam.x = (u16)(pe->x28 >> 8);
    pe->oam.y = pe->x2C >> 8;
}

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
        do { t0 = gUnk_080769B0[0]; } while (0);

        do { t1 = gUnk_080769B0[1]; } while (0);

        pe = &gUnk_030001D8[gUnk_030001D0];

        gUnk_030001D0++;

        spawn(pe, t0);

        pe = &gUnk_030001D8[gUnk_030001D0];

        gUnk_030001D0++;

        do { asm("" :: "r"(t0)); } while (0);
        spawn2(pe, t1);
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
