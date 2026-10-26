/* NONMATCHING: register allocation (ROM keeps the &gUnk_0807CA94 symbol in ip, loads x58 before CA98) */
#include "global.h"

struct Gd {
    s32 cnt;
    u16 h4[12];
    u32 x1C[12];
    u8 x4C[12];
    u8 x58[12];
    u16 x64;
    u16 x66;
};
struct H {
    u8 *p[12];
    u16 x30;
    u16 x32;
};

extern struct Gd *gUnk_0807CA94;
extern struct H *gUnk_0807CA98;
void CpuSet(void *src, void *dst, u32 ctrl);

void sub_0802EE54(void)
{
    s32 n;
    s32 i;
    volatile u16 z;

    n = (s16)(gUnk_0807CA98->x30 = gUnk_0807CA94->cnt);
    z = 0;
    CpuSet((void *)&z, gUnk_0807CA98, 0x01000018);
    for (i = 0; i < n; i++) {
        u8 *v = (u8 *)gUnk_0807CA94 + (gUnk_0807CA94->x58[i] * 0xC00 + 0x68);

        gUnk_0807CA98->p[gUnk_0807CA94->x4C[i]] = v;
    }
    gUnk_0807CA98->x32 = 0;
}
