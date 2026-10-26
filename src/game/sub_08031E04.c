#include "global.h"

struct Unk08031E04 {
    u32 x00;
    u8 pad_04[0x48];
    u8 x4C[12];
    u8 x58[12];
    u8 pad_64[4];
    u8 x68[1];
};

extern u8 gUnk_03000290;
extern struct Unk08031E04 *gUnk_0807CA94;

void sub_0802A430(u32, void *, u32);
s32 sub_0802F12C(void *);
void sub_0802EEC8(u32);
void CpuSet(const void *src, void *dst, u32 control);

s32 sub_08031E04(void)
{
    struct Unk08031E04 *s;
    s32 i;
    u32 mask;
    u32 n;

    sub_0802A430(gUnk_03000290 + 2, gUnk_0807CA94, 0x68);
    s = gUnk_0807CA94;
    if (s->x00 <= 0xC) {
        for (i = 0, n = 3; i < 12; i++, n++) {
            sub_0802A430(n, (u8 *)gUnk_0807CA94 + 0x68 + i * 0xC00, 0xC00);
        }
        mask = 0;
        for (i = 0; (u32)i < s->x00; i++) {
            u32 a = gUnk_0807CA94->x58[i];
            s32 b = gUnk_0807CA94->x4C[i];
            if (a > 0xB || b < 0 || b > 0xB) {
                u16 z;
                u16 *zp = &z;
                *zp = 0;
                CpuSet(zp, gUnk_0807CA94, 0x01000034);
                return 0;
            }
            if (sub_0802F12C((u8 *)gUnk_0807CA94 + 0x68 + a * 0xC00) == 0) {
                mask |= 1 << b;
            }
        }
        if (mask == 0) {
            return 1;
        }
        for (i = 0; i < 12; i++) {
            if (mask & (1 << i)) {
                sub_0802EEC8(i);
            }
        }
    }
    return 0;
}
