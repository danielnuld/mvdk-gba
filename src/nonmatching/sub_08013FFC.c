/* NONMATCHING: 10 diff lines. s8 t[2][8] plus a loop-body copy s8 *b = t[1] give the ROM frame, the r4/sl copy of &t[1] and every register. Left: (1) ROM sets sl = r4 before the loop entry test, ours in the loop preheader after it (it is loop.c-hoisted here); (2) ROM keeps the &gUnk_08078900 pool load in the loop (ldr r1 before the multiply); ours hoists it (loop.c: threshold*savings*life >= insn_count, life 9) and reload rematerialises it after the multiply. A function-scope b set before the loop gets REG_EQUIV fp+8 and is folded away. */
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

    memcpy(t[0], gUnk_080763DC, 6);
    memcpy(t[1], gUnk_080763E2, 6);
    for (i = start; i <= 8; i++) {
        e = &gUnk_08078900[(u8)(i - start)];
        k = i - start;
        {
        s8 *b = t[1];


        if (Usable(e, k)) {
            if (i == gUnk_03000058)
                sub_0801369C(gUnk_080787D8, gUnk_03000052, 0, t[0][k], *(s16 *)((u8 *)gUnk_08078628 + k * 8), *(s16 *)((u8 *)gUnk_08078628 + 4 + k * 8));
            else
                sub_0801369C(gUnk_080787D8, gUnk_03000052, 0, b[k], *(s16 *)((u8 *)gUnk_08078628 + k * 8), *(s16 *)((u8 *)gUnk_08078628 + 4 + k * 8)); }
        }
    }
}
