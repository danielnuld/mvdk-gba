/* NONMATCHING: registers and block layout: cur/snd/keys live in different regs, the x1124 store is not shared as in the ROM */
#include "global.h"

struct AnimFrame {
    u8 x0;
    u8 x1;
    u8 pad2[6];
    void *x8;
    u8 padC[0x18];
};

struct AnimDef {
    u16 x0;
    u16 x2;
    u16 x4;
    u16 x6;
    u8 x8;
    u8 pad9[3];
    struct AnimFrame *frames;
    u32 *x10;
    u32 *x14;
};

struct AnimState {
    struct AnimDef *def;
    u16 x4;
    u16 x6;
    u16 x8;
    u16 xA;
    u8 xC;
    u8 xD;
    u16 xE;
    u8 x10;
    u8 pad11[3];
};

struct Ent {
    s32 id;
    u8 x4;
    u8 x5;
    u8 x6;
    u8 pad7;
    s32 x8;
    void (*xC)(void);
    s16 x10;
    u8 pad12[2];
};

struct Menu {
    u8 x0;
    u8 x1;
    u8 pad2[2];
    struct Ent ents[3];
    struct Ent items[6];
    s32 xB8;
    u8 padBC[4];
    u32 xC0;
    void (*xC4)(void);
    void (*xC8)(u16 *);
};

struct G {
    struct AnimState anim[14];
    u8 *x118;
    u8 *x11C;
    u8 x120[0x800];
    u8 x920[0x800];
    u8 pad1120[4];
    s32 x1124;
    struct Menu *x1128;
    s16 x112C;
    s16 x112E;
    u8 pad1130[12];
    u16 x113C;
};

extern struct G *gUnk_030000FC;
extern u16 gKeysPressed;
extern u16 gUnk_03001730[];

void sub_080331FC(void);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_08028474(s32 a);
void sub_080070E8(u32 a, u32 b);
void sub_08071C24(void);
u32 sub_08071FE4(void);
void sub_0807204C(u32 a, u32 b, u32 c);
void sub_080280CC(struct AnimState *a, s32 n);
void sub_0801B310(void);
void CpuSet(void *src, void *dst, u32 ctrl);

void sub_08028C08(void)
{
    s32 snd = 0xB2;
    u32 up = 0x40;
    u32 down = 0x80;
    s32 i;
    s32 cur, n;
    struct G *g;
    u16 z0, z1;
    u16 keys;

    sub_080331FC();
    g = gUnk_030000FC;
    if (g->x1128->xC0 & 1) {
        up = 0x20;
        down = 0x10;
        snd = 0x17;
    }
    cur = g->x1124;
    keys = gKeysPressed;
    if (keys & up) {
        n = cur - 1;
        g->x1124 = n;
        if (n < 0) {
            if (g->x1128->xC0 & 2)
                n = 0;
            else
                n = g->x1128->x0 - 1;
            g->x1124 = n;
        }
        gUnk_030000FC->x112E = 1;
        if (gUnk_030000FC->x1124 != cur)
            sub_08071990(snd, 8, 0x10, 0x40, 0, 0x80, 0);
    } else if (keys & down) {
        n = cur + 1;
        g->x1124 = n;
        if (n >= g->x1128->x0) {
            if (g->x1128->xC0 & 2)
                n = g->x1128->x0 - 1;
            else
                n = 0;
            g->x1124 = n;
        }
        gUnk_030000FC->x112E = 1;
        if (gUnk_030000FC->x1124 != cur)
            sub_08071990(snd, 8, 0x10, 0x40, 0, 0x80, 0);
    } else if (keys & 1) {
        struct Ent *e = &g->x1128->ents[cur];
        if (e->x8 != -1) {
            sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
            sub_08028474(e->x8);
        }
        if (e->xC != 0)
            e->xC();
    } else if (keys & 2) {
        if (g->x1128->xB8 == -1) {
            sub_080070E8(3, 1);
        } else {
            sub_08071C24();
            sub_08028474(gUnk_030000FC->x1128->xB8);
            if (sub_08071FE4() != 0xA)
                sub_0807204C(0xA, 0x80, 1);
        }
        sub_08071990(0x16, 8, 0x10, 0x40, 0, 0x80, 0);
    }
    for (i = 0; i < 14; i++)
        sub_080280CC(&gUnk_030000FC->anim[i], -1);
    if (gUnk_030000FC->x1128->xC4 != 0)
        gUnk_030000FC->x1128->xC4();
    gUnk_030000FC->x113C += 0x50;
    gUnk_03001730[6] = gUnk_030000FC->x113C >> 8;
    sub_0801B310();
    if (gUnk_030000FC->x112C != 0) {
        z0 = 0;
        CpuSet(&z0, gUnk_030000FC->x120, 0x01000400);
        z1 = 0;
        CpuSet(&z1, gUnk_030000FC->x920, 0x01000400);
        gUnk_030000FC->x112C = 0;
    }
}
