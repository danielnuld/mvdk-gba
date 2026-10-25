#include "player.h"

/* an animation frame (0x24 bytes): +1 duration, +2/+3 x/y offsets */
struct EffFrame {
    u8 x00;
    u8 duration;
    s8 dx;
    u8 dy;
    u8 pad_04[0x20];
};

struct EffDesc {
    u8 pad_00[3];
    u8 count;   /* +03 */
    u16 x04;
    u8 pad_06[2];
    s32 flags;  /* +08: sign bit = keep +30; 0x20000000 = vflip; 0x10000000 = hflip */
    u8 pad_0C[4];
    u8 x10;
};

struct Effect {
    u8 pad_00[2];
    u8 frame;  /* +02 */
    u8 count;  /* +03 */
    u8 pad_04[0x14];
    s32 x;     /* +18, 8.8 */
    s32 y;     /* +1C */
    u8 pad_20[8];
    u16 x28;
    u16 x2A;
    u8 timer;  /* +2C */
    u8 pad_2D[2];
    u8 x2F;
    u16 x30;
    u16 x32;
    u16 x34;
    u16 x36;
    u8 pad_38[8];
    struct OamData oam;  /* +40 */
    struct EffDesc *desc;     /* +48 */
    struct EffFrame *frames;  /* +4C */
};

/* (re)starts an effect from its descriptor: timers, flips, frame 0 and the OAM x/y */
void sub_08041B28(struct Effect *e)
{
    e->timer = e->frames[e->frame].duration;
    e->count = e->desc->count;
    e->x32 = e->desc->x04;
    e->x34 = e->x32 >> 5;
    e->x36 = e->x32 >> 2;
    e->x2F = e->desc->x10;
    if (e->desc->flags >= 0)
        e->x30 = 0;
    if (e->desc->flags & 0x20000000)
        e->oam.vFlip = 1;
    if (e->desc->flags & 0x10000000)
        e->oam.hFlip = 1;
    e->x2A = 0;
    e->x28 = 0;
    e->frame = 0;
    e->oam.x = (u16)(e->x >> 8) + e->frames->dx;
    e->oam.y = (e->y >> 8) + e->frames[e->frame].dy;
}
