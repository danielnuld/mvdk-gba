/* NONMATCHING: registers only; ROM has e in r1 and k in r0 in the first loop, we get e r2, k r1 */
#include "global.h"

struct Ent {
    u8 pad_00[8];
    u8 x08;
    u8 x09;
};

struct W {
    u8 pad_00[4];
    u32 count;
    u8 pad_08[0x100];
    struct Ent *ent[1];
};

extern u8 *gUnk_03000924;
extern struct W *gUnk_08078210;
extern s32 gUnk_03000940[];
extern u8 *gUnk_030008DC;

void CpuSet(const void *src, void *dst, u32 control);
void sub_08038600(void);
void *sub_08034854(u32 size);

void sub_080040D8(void)
{
    u16 zero;
    u16 *zp = &zero;
    u32 i;
    s32 j;
    struct Ent *e;
    u32 k;

    *zp = 0;
    CpuSet(&zero, gUnk_03000924, 0x0100021C);
    for (i = 0; i < gUnk_08078210->count; i++) {
        e = gUnk_08078210->ent[i];
        if (e->x08 != 0) {
            k = e->x09;
            k -= 1;
            if (k > 0x1d)
                k = 0;
            *(u32 *)(gUnk_03000924 + e->x08 * 0x78 + k * 4 - 0x78) = i + 1;
        }
    }
    sub_08038600();
    for (i = 0; (s32)i < 9; i++) {
        j = 0;
        if (*(u32 *)(gUnk_03000924 + i * 0x78) != 0) {
            while (++j < 0x1e && *(u32 *)(gUnk_03000924 + i * 0x78 + j * 4) != 0)
                ;
        }
        gUnk_03000940[i] = j;
    }
    gUnk_030008DC = sub_08034854(0xF4);
    *(u32 *)(gUnk_030008DC + 0xF0) = 0;
}
