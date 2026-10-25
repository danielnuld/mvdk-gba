#include "player.h"

extern u8 gUnk_0300050A;
extern u8 gUnk_0300050B;
extern u8 gUnk_0300050C;
extern u8 gUnk_0300050D;
extern u8 gUnk_0300050E;
extern u8 gUnk_0300050F;
extern u8 gUnk_03001D00;
extern u16 gUnk_03000516;
extern u8 gUnk_030004E9;
extern u8 gUnk_086622A8[];

u8 sub_0805C718(struct Player *o);
u8 sub_08038DF4(u32, u32, u32, u16, u16, u32);
void sub_0804A644(struct Player *p, s32 anim, u8 flip, u8 palette, void *table);

#define SPAWN(XOFF, FINAL)                                                                   \
    if (gUnk_0300050E != 0 || gUnk_03001D00 != 0 || gUnk_03000516 != 0) {                    \
        sub_08038DF4(0xFF, 0xAF, 0, (o->x >> 8) + XOFF, (u32)(o->y << 8) >> 16, 0);          \
    } else {                                                                                 \
        if (gUnk_0300050C == 2) {                                                            \
            gUnk_0300050B = 1;                                                               \
            sub_08038DF4(0xFF, 0xAF, 0, (o->x >> 8) + XOFF, (u32)(o->y << 8) >> 16, 0);      \
        } else {                                                                             \
            if (gUnk_0300050F != 0)                                                          \
                sub_08038DF4(0xFF, 0xAE, 0, (o->x >> 8) + XOFF, (u32)(o->y << 8) >> 16, 0);  \
            else                                                                             \
                sub_08038DF4(0xFF, 0xCA, 0, (o->x >> 8) + XOFF, (o->y >> 8) + 8, 0);         \
            gUnk_0300050F ^= 1;                                                              \
        }                                                                                    \
        gUnk_0300050C++;                                                                     \
        if (gUnk_0300050C > 2)                                                               \
            gUnk_0300050C = 0;                                                               \
    }                                                                                        \
    gUnk_0300050E++;                                                                         \
    if (gUnk_03000516 != 0)                                                                  \
        gUnk_03000516 = gUnk_03000516 - 1;                                                   \
    if (gUnk_0300050E == gUnk_0300050D)                                                      \
        gUnk_0300050E = 0;                                                                   \
    gUnk_0300050A = FINAL;

void sub_0805C0E8(struct Player *o)
{
    s16 *t;
    u16 v;

    if (sub_0805C718(o) == 0) {
        t = &o->x54;
        if (*t == 6) {
            if (gUnk_0300050A != 0) {
                SPAWN(0xC, 0)
            } else {
                SPAWN(0x34, 1)
            }
        } else if (o->x0C & 1) {
            v = *t;
            sub_0804A644(o, 4, o->x40 ^ 1, gUnk_030004E9, gUnk_086622A8);
            *t = v;
        }
    }
}
