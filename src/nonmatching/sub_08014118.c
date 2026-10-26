/* NONMATCHING: instruction order only: in the 4 sub_080138D0 tails the ROM loads the table base (ldr) before the i<<3 scale; ours scales first; rest matches */
#include "global.h"

extern u8 gUnk_0300005D;
extern u8 gUnk_03000058;
extern u16 gUnk_0300004E;
extern u16 gUnk_03000050;
extern const u8 gUnk_080763CC[];
extern const u8 gUnk_080763D6[];
extern const u8 gUnk_080763DC[];
extern const u8 gUnk_080763E2[];
extern const u8 gUnk_080763E8[];
extern const u8 gUnk_080763ED[];
extern s16 gUnk_080785E0[];
extern s16 gUnk_080785B0[];
extern u8 gUnk_080787A8[];
extern u8 gUnk_080787C0[];

void *memcpy(void *, const void *, u32);
void sub_08013A48(u8 i, u8 flag, s8 pal, s16 x, s16 y);
void sub_0801369C(void *f, u16 tile, u8 idx, s32 pal, s16 x, s16 y);
void sub_080138D0(void *f, u8 idx, s8 pal, s16 x, s16 y);
void sub_08013EE0(u8 start);
void sub_08013FFC(u8 start);

#define PX(t, i) (*(s16 *)((u8 *)(t) + (i) * 8))
#define PY(t, i) (*(s16 *)((u8 *)(t) + 4 + (i) * 8))
static inline void Pos(void *f, u8 idx, s8 pal, s16 *t, u32 i)
{
    sub_080138D0(f, idx, pal, *(s16 *)((u8 *)t + i * 8), *(s16 *)((u8 *)t + 4 + i * 8));
}
#define PY32(t, i) (*(s32 *)((u8 *)(t) + 4 + (i) * 8))

void sub_08014118(void)
{
    s8 a[6];
    s8 b[6];
    s8 c[6];
    s8 d[6];
    u8 i;
    u32 j;

    if (gUnk_0300005D != 0) {
        memcpy(a, gUnk_080763CC, 6);
        memcpy(b, gUnk_080763D6, 6);
        memcpy(c, gUnk_080763DC, 6);
        memcpy(d, gUnk_080763E2, 6);
        for (i = 0; i < 4; i++) {
            if (i == gUnk_03000058) {
                sub_08013A48(i, 1, c[i], PX(gUnk_080785E0, i), PY(gUnk_080785E0, i));
                sub_0801369C(gUnk_080787A8, gUnk_0300004E, 0, a[i], PX(gUnk_080785E0, i), PY(gUnk_080785E0, i));
                sub_0801369C(gUnk_080787A8, gUnk_03000050, 1, a[i], PX(gUnk_080785E0, i), (s16)(PY32(gUnk_080785E0, i) + 0x40));
            } else {
                sub_08013A48(i, 0, d[i], PX(gUnk_080785E0, i), PY(gUnk_080785E0, i));
                sub_0801369C(gUnk_080787A8, gUnk_0300004E, 0, b[i], PX(gUnk_080785E0, i), PY(gUnk_080785E0, i));
                sub_0801369C(gUnk_080787A8, gUnk_03000050, 1, b[i], PX(gUnk_080785E0, i), (s16)(PY32(gUnk_080785E0, i) + 0x40));
            }
        }
        if (i == gUnk_03000058)
            Pos(gUnk_080787C0, 0, a[i], gUnk_080785E0, i);
        else
            Pos(gUnk_080787C0, 0, b[i], gUnk_080785E0, i);
        j = i + 1;
        if (j == gUnk_03000058)
            Pos(gUnk_080787C0, 1, a[i], gUnk_080785E0, j);
        else
            Pos(gUnk_080787C0, 1, b[i], gUnk_080785E0, j);
        sub_08013FFC(i + 2);
    } else {
        memcpy(a, gUnk_080763E8, 5);
        memcpy(b, gUnk_080763ED, 5);
        for (i = 0; i < 3; i++) {
            if (i == gUnk_03000058) {
                sub_08013A48(i, 1, a[i], PX(gUnk_080785B0, i), PY(gUnk_080785B0, i));
                sub_0801369C(gUnk_080787A8, gUnk_0300004E, 0, a[i], PX(gUnk_080785B0, i), PY(gUnk_080785B0, i));
                sub_0801369C(gUnk_080787A8, gUnk_03000050, 1, a[i], PX(gUnk_080785B0, i), (s16)(PY32(gUnk_080785B0, i) + 0x40));
            } else {
                sub_08013A48(i, 0, b[i], PX(gUnk_080785B0, i), PY(gUnk_080785B0, i));
                sub_0801369C(gUnk_080787A8, gUnk_0300004E, 0, b[i], PX(gUnk_080785B0, i), PY(gUnk_080785B0, i));
                sub_0801369C(gUnk_080787A8, gUnk_03000050, 1, b[i], PX(gUnk_080785B0, i), (s16)(PY32(gUnk_080785B0, i) + 0x40));
            }
        }
        i++;
        if (i == gUnk_03000058)
            Pos(gUnk_080787C0, 0, a[i], gUnk_080785B0, i);
        else
            Pos(gUnk_080787C0, 0, b[i], gUnk_080785B0, i);
        j = i + 1;
        if (j == gUnk_03000058)
            Pos(gUnk_080787C0, 1, a[i], gUnk_080785B0, j);
        else
            Pos(gUnk_080787C0, 1, b[i], gUnk_080785B0, j);
        sub_08013EE0(i + 2);
    }
}
