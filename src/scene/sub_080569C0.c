#include "player.h"

#define REG_DISPCNT (*(volatile u16 *)0x04000000)

struct Ent12 {
    s32 x00;
    s32 x04;
    s32 x08;
};

struct Ent8 {
    s32 x00;
    s32 x04;
};

struct ChanA {
    u16 n;
    u16 pad;
    struct Ent12 *p;
};

struct ChanB {
    u16 n;
    u16 pad;
    struct Ent8 *p;
};

struct Unk080569C0 {
    u8 pad_00[0x34];
    struct ChanA c[8];
    struct ChanB d[4];
};

extern s32 gUnk_03001BE8;
extern u16 gUnk_03001C30, gUnk_03001C28, gUnk_03001BFC, gUnk_03001C14;
extern u16 gUnk_03001C10, gUnk_03001BF0, gUnk_03001C2C, gUnk_03001BE0;
extern s32 gUnk_03001C04, gUnk_03001C08, gUnk_03001BE4, gUnk_03001C1C;
extern s32 gUnk_03001BEC, gUnk_03001C20, gUnk_03001C0C, gUnk_03001BF4;

#define DLOOP(k, set, clr)     if (o->d[k].n) {         for (i = 0; i < o->d[k].n; i++) {             if (o->d[k].p[i].x00 == gUnk_03001BE8)                 REG_DISPCNT |= set;             else if (o->d[k].p[i].x04 == gUnk_03001BE8)                 REG_DISPCNT &= clr;         }     }

#define CLOOP(k, idx, dest)     if (idx < o->c[k].n) {         while (o->c[k].p[idx].x08 < gUnk_03001BE8 && idx < o->c[k].n - 1)             idx++;         if (gUnk_03001BE8 == o->c[k].p[idx].x08)             dest = o->c[k].p[idx].x00;         else if (gUnk_03001BE8 < o->c[k].p[idx].x08)             dest += o->c[k].p[idx].x04;     }

void sub_080569C0(struct Unk080569C0 *o)
{
    u16 i;

    DLOOP(0, 0x100, 0xFEFF)
    DLOOP(1, 0x200, 0xFDFF)
    DLOOP(2, 0x400, 0xFBFF)
    DLOOP(3, 0x800, 0xF7FF)
    CLOOP(0, gUnk_03001C30, gUnk_03001C04)
    CLOOP(1, gUnk_03001C28, gUnk_03001C08)
    CLOOP(2, gUnk_03001BFC, gUnk_03001BE4)
    CLOOP(3, gUnk_03001C14, gUnk_03001C1C)
    CLOOP(4, gUnk_03001C10, gUnk_03001BEC)
    CLOOP(5, gUnk_03001BF0, gUnk_03001C20)
    CLOOP(6, gUnk_03001C2C, gUnk_03001C0C)
    CLOOP(7, gUnk_03001BE0, gUnk_03001BF4)
}
