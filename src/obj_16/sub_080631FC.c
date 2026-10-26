#include "player.h"

extern const u8 gUnk_08076FC4[];
extern const u8 gUnk_08076FC8[];
extern u8 gUnk_030019DC;
extern u8 gUnk_0300196C;
extern struct Player *gUnk_03001C78;

void *memcpy(void *, const void *, u32);
void sub_080035C0(u32 a, u32 b);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_0804138C(u32 type, u32 dir, u32 x, u32 y);

void sub_080631FC(u8 n)
{
    u8 snd[3];
    u16 off[3];
    s16 dx;

    memcpy(snd, gUnk_08076FC4, 3);
    memcpy(off, gUnk_08076FC8, 6);
    dx = off[n - 1] + 0x10;
    gUnk_030019DC = gUnk_0300196C;
    gUnk_0300196C = n;
    sub_080035C0(gUnk_0300196C, gUnk_030019DC);
    sub_08071990(snd[n - 1], 8, 0x10, 0x40, 0, 0x80, 0);
    sub_0804138C((u8)(n + 2), 0, (u16)(dx + (gUnk_03001C78->x >> 8)), (u16)((gUnk_03001C78->y >> 8) + 0x1A));
}
