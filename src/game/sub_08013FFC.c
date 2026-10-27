#include "global.h"

struct Ent {
    u8 pad[8];
    u8 x8;
    u8 pad2[0x30A];
    u8 x313;
    u8 pad3[0x68];
};

extern struct Ent *gUnk_08078900;
extern const u8 gUnk_080763DC[];
extern const u8 gUnk_080763E2[];
extern s16 gUnk_08078628[];
extern u8 gUnk_080A8668;
extern u8 gUnk_03000058;
extern u16 gUnk_03000052;
extern u8 gUnk_080787D8[];

void *memcpy(void *, const void *, u32);
void sub_0801369C(void *f, u16 tile, u8 idx, s32 pal, s16 x, s16 y);

static inline u8 Usable(struct Ent *e, u8 k)
{
    if (k != 3 && (e->x313 & 0x80) && e->x8 >= gUnk_080A8668)
        return 1;
    return 0;
}

void sub_08013FFC(u8 start)
{
    s8 t[2][8];
    u8 i;
    s32 k;
    struct Ent *e;
    s8 *b;

    memcpy(t[0], gUnk_080763DC, 6);
    memcpy(t[1], gUnk_080763E2, 6);
    for (i = start, b = t[1]; i <= 8; i++) {
        {
            u8 j = i - start;
            e = &gUnk_08078900[j];
        }
        k = i - start;
        if (Usable(e, k)) {
            if (i == gUnk_03000058)
                sub_0801369C(gUnk_080787D8, gUnk_03000052, 0, t[0][k], *(s16 *)((u8 *)gUnk_08078628 + k * 8), *(s16 *)((u8 *)gUnk_08078628 + 4 + k * 8));
            else
                sub_0801369C(gUnk_080787D8, gUnk_03000052, 0, b[k], *(s16 *)((u8 *)gUnk_08078628 + k * 8), *(s16 *)((u8 *)gUnk_08078628 + 4 + k * 8));
        }
    }
}
