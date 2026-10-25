#include "player.h"

extern const u8 gUnk_08076FB8[];
extern const s16 gUnk_08076FBC[];
extern u8 gUnk_030019DC;
extern u8 gUnk_0300196C;
extern struct Player *gUnk_03001C78;

void *memcpy(void *, const void *, u32);
void sub_080035C0(u32, u32);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_0804138C(u8 type, s32 dir, u16 x, u16 y);

void sub_0805F210(u8 n)
{
    u8 a[3];
    s16 b[3];
    s16 off;

    memcpy(a, gUnk_08076FB8, 3);
    memcpy(b, gUnk_08076FBC, 6);
    off = b[n - 1] + 0x10;
    gUnk_030019DC = gUnk_0300196C;
    gUnk_0300196C = n;
    sub_080035C0(gUnk_0300196C, gUnk_030019DC);
    sub_08071990(a[n - 1], 8, 0x10, 0x40, 0, 0x80, 0);
    sub_0804138C(n + 2, 0, off + (gUnk_03001C78->x >> 8), (gUnk_03001C78->y >> 8) + 0x1A);
}
