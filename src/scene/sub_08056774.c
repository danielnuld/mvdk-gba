#include "player.h"
#include "gba.h"

#define REG_DISPCNT (*(volatile u16 *)0x04000000)

struct Unk08056774e {
    u16 n;
    u16 pad;
    u32 *p;
};

struct Unk08056774 {
    u8 pad_00[0x34];
    struct Unk08056774e e[12];
};

extern u8 gUnk_030009EC;
extern u16 gUnk_03001C30, gUnk_03001C28, gUnk_03001BFC, gUnk_03001C14;
extern u16 gUnk_03001C10, gUnk_03001BF0, gUnk_03001C2C, gUnk_03001BE0;
extern u32 gUnk_03001C04, gUnk_03001C08, gUnk_03001BE4, gUnk_03001C1C;
extern u32 gUnk_03001BEC, gUnk_03001C20, gUnk_03001C0C, gUnk_03001BF4;
u16 sub_08032814(void *o, u32 a);

void sub_08056774(struct Unk08056774 *o)
{
    REG_BLDCNT = 0xFF;
    REG_BLDALPHA = 0;
    REG_BLDY = 0x15;
    REG_DISPCNT &= 0xF0FF;
    gUnk_030009EC = 1;
    gUnk_03001C30 = 0;
    gUnk_03001C28 = 0;
    gUnk_03001BFC = 0;
    gUnk_03001C14 = 0;
    gUnk_03001C10 = 0;
    gUnk_03001BF0 = 0;
    gUnk_03001C2C = 0;
    gUnk_03001BE0 = 0;
    gUnk_03001C04 = 0;
    gUnk_03001C08 = 0;
    gUnk_03001BE4 = 0;
    gUnk_03001C1C = 0;
    gUnk_03001BEC = 0;
    gUnk_03001C20 = 0;
    gUnk_03001C0C = 0;
    gUnk_03001BF4 = 0;
    if (o->e[8].n || o->e[9].n || o->e[10].n || o->e[11].n) {
        REG_DISPCNT |= sub_08032814(o, 0) & 0xF0FF;
        if (o->e[8].n && *o->e[8].p == 0)
            REG_DISPCNT |= 0x100;
        if (o->e[9].n && *o->e[9].p == 0)
            REG_DISPCNT |= 0x200;
        if (o->e[10].n && *o->e[10].p == 0)
            REG_DISPCNT |= 0x400;
        if (o->e[11].n && *o->e[11].p == 0)
            REG_DISPCNT |= 0x800;
    } else {
        REG_DISPCNT |= sub_08032814(o, 0);
    }
    if (o->e[0].n)
        gUnk_03001C04 = *o->e[0].p;
    if (o->e[1].n)
        gUnk_03001C08 = *o->e[1].p;
    if (o->e[2].n)
        gUnk_03001BE4 = *o->e[2].p;
    if (o->e[3].n)
        gUnk_03001C1C = *o->e[3].p;
    if (o->e[4].n)
        gUnk_03001BEC = *o->e[4].p;
    if (o->e[5].n)
        gUnk_03001C20 = *o->e[5].p;
    if (o->e[6].n)
        gUnk_03001C0C = *o->e[6].p;
    if (o->e[7].n)
        gUnk_03001BF4 = *o->e[7].p;
}
