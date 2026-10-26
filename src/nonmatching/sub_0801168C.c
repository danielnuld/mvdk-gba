/* NONMATCHING: &gUnk_03000058 reloaded (not CSE-d) and register/prologue (push {lr}) differ; memcpy tail not cross-jumped */
#include "global.h"
#include "gba.h"

struct Ctx {
    u8 pad_00[8];
    u8 x08;
    u8 pad_09[0x30A];
    u8 x313;
    u8 pad_314[0x37C - 0x314];
};

struct Unk03001730 {
    u8 pad_00[2];
    u16 x02;
    u8 pad_04[2];
    u16 x06;
    u16 x08;
    u16 x0A;
};

extern struct Unk03001730 gUnk_03001730;
extern struct Ctx *gUnk_08078900;
extern u8 gUnk_03000058;
extern u8 gUnk_0300005D;
extern u8 gUnk_0807638C[];
extern u8 gUnk_080763AC[];
extern u8 gUnk_080A8668;

void *memcpy(void *, const void *, u32);

static inline u8 check(struct Ctx *c)
{
    if (gUnk_03000058 != 3 && (c->x313 & 0x80) != 0 && c->x08 >= gUnk_080A8668)
        return 1;
    return 0;
}

void sub_0801168C(u8 a)
{
    u8 buf[32];

    if (a != 0) {
        if (gUnk_0300005D != 0)
            memcpy(buf, gUnk_0807638C, 32);
        else
            memcpy(buf, gUnk_080763AC, 32);
        gUnk_03001730.x08 = -(s8)buf[gUnk_03000058];
        if (check(gUnk_08078900 + gUnk_03000058))
            gUnk_03001730.x0A = 0xFF00;
        *(volatile u16 *)0x04000000 = 0x1F40;
        REG_BLDCNT = 0x3B44;
        REG_BLDALPHA = 0x808;
    } else {
        gUnk_03001730.x06 = 0;
        gUnk_03001730.x0A = 0;
        gUnk_03001730.x08 = 0;
        gUnk_03001730.x02 = 0;
        *(volatile u16 *)0x04000000 = 0x1B40;
    }
}
