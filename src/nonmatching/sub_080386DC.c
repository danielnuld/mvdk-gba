/* NONMATCHING: only the registers of two gcse-hoisted addresses differ (ROM: gUnk_03001A3C in ip, gUnk_03001A4C in sl; ours swapped, pseudo numbers come from the pool-label hash order). Zeros: literal 0 stores (a u16 store first so the u8 ones reuse its register) and volatile CpuSet fill locals
 * Round 7: an unused static inline storing to k=1..9 externs (lcpad, .LCn shift) gives 18-22 lines, dead block-scoped locals do not change the hash size, do { } while (0) around either store breaks the hoisting (48-56), chained/cast stores no change.
 * Round 8: in the RTL 1944/A3C are loop.c-made pseudos (394/395, loads emitted in that order) and A4C/1980 gcse temps (380/381); the ROM emits A4C's load before A3C's, so the swap is in the emission order, not only the allocation. Dead `{ u32 t_ = (u32)(&sym + n); }` locals take .LCn labels without code (this matched sub_0804A794): 600 random pad counts before 1944/A3C/A4C/1980, and an unused static inline with 0-39 pads plus 0-11 between A3C and A4C, never flip it (8-24 lines).
 * Round 12: empty asm uses of either address at 9 points (8-56), address-taken labels (22+), pointer locals (58): no gain.
 * Round 13: not retried (time spent on the 0x108 constant shape shared with sub_08006968/sub_08005FA0).
 * Round 14: not retried (time spent on sub_0800ED18 / sub_0803095C).
 * Round 15: not retried (time spent on sub_080041B8 / sub_08005FA0).
 * Round 16: mechanism. All five addresses (1944, A3C, A4C, 1980, 1938) are gcse PRE copies at the end of bb 20,
 * emitted in expression-index order (first appearance) but numbered in hash-bucket order; the gcse hash of
 * (mem (symbol_ref "*.LCn")) depends on the label NAME (LC38 158, LC39 159, LC40 108: drops at each new decade,
 * 171 buckets), so LC38/LC39 (1944/A3C) get the last numbers. Allocation is positional (r7, ip, r8, r9, sl in
 * priority order, ties by pseudo number), so the ROM needs number(A3C) < 1980 < 1938 < A4C. A dead
 * `{ u32 t_ = (u32)&gUnk_03001A4C; }` before the first statement gives A4C label LC0 (hash 140) and exactly the ROM
 * registers (A3C ip, A4C sl), but the hoisted loads are still emitted A3C first (pool order swapped, still 8 lines):
 * the ROM also needs A4C's expression to appear in the insn stream before A3C's at gcse time, i.e. a reference that
 * survives cse's dead-code pass but is deleted after gcse. Empty asm("") fillers (live-length) cannot do it (A4C dies
 * before 1980/1938), asm uses of &A4C later add a ref (20-58).
 */
#include "player.h"

struct Cur {
    u8 pad00[0x20];
    u32 x20;
};

struct A70 {
    u8 pad00[0x15];
    u8 x15;
    u8 pad16;
    u8 x17;
    u8 x18;
};

extern u16 gUnk_03001930;
extern u16 gUnk_0300192C;
extern u8 gUnk_03001C7C;
extern u8 gUnk_0300197C;
extern u16 *gUnk_03001A54;
extern s8 gUnk_03001924;
extern u8 gUnk_030019F0;
extern u8 gUnk_03001970;
extern u8 gUnk_030019EC;
extern s8 gUnk_03000B80;
extern u32 gUnk_03001988;
extern u32 gUnk_03001958;
extern u32 gUnk_03001A58;
extern u8 gUnk_03001950;
extern u8 gUnk_0300198C;
extern u8 gUnk_030019FC;
extern u8 gUnk_0300194C;
extern s32 gUnk_030009C0;
extern s16 gUnk_030012F8;
extern s32 *gUnk_08B2D380[];
extern s32 *gUnk_08B2CFD0[];
extern s8 gUnk_03000B58;
extern s8 gUnk_03000B74;
extern u8 gUnk_030019E8;
extern u8 gUnk_030019B0;
extern u8 gUnk_03001994;
extern u8 gUnk_0300199C;
extern u32 gUnk_03000B6C;
extern struct Cur gUnk_03000B90;
extern u8 gUnk_03001A30[];
extern u16 gUnk_03001724;
extern u16 gUnk_030012A0;
extern u16 gUnk_030012F4;
extern u16 gUnk_03001710;
extern struct A70 gUnk_03001A70;
extern u8 gUnk_03001944;
extern u8 gUnk_03001A4C;
extern u16 gUnk_03001A3C;
extern u8 gUnk_03001980;
extern u32 gUnk_03001938;
extern u8 gUnk_03001A10[];
extern u8 gUnk_030019C0[];
extern u32 gUnk_030019A0;
extern u8 gUnk_03001A60;
extern u8 gUnk_03001A40;
extern u8 gUnk_030019A4;
extern u8 gUnk_03001A50;
extern u8 gUnk_03001978;
extern u8 gUnk_03001A24;
extern u8 gUnk_030019DC;
extern u8 gUnk_0300196C;
extern s8 gUnk_03001934;
extern u8 gUnk_03000938;
extern u8 gUnk_03001A20;
extern u8 gUnk_030019D8;
extern u8 gUnk_03001A38;
extern u8 gUnk_03001B60;
extern u8 gUnk_03001B68;
extern u8 gUnk_03001B74;
extern u8 gUnk_03001B5C;
extern u8 gUnk_03001B64;
extern u8 gUnk_03001B50;
extern u16 gUnk_03001B70;
extern u16 gUnk_03001B58;
extern u8 gUnk_030019F8;
extern u8 gUnk_03001A2C;
extern u8 gUnk_03001920;
extern u32 gUnk_03001960;
extern u8 gUnk_030019A8;
extern u32 gUnk_03001A1C;
extern u8 gUnk_03001A48;

void CpuSet(void *src, void *dst, u32 ctrl);
void sub_08034790(void *src, void *dst, u32 c);
void sub_08042FB0(u16 *tileNum, u16 *vramOffset);
void sub_08057294(void);
void sub_0800ED18(u16 *, u16 *);
void sub_080091A8(u16 *, u16 *);
void sub_08042508(u16 *tileNum, u16 *vramOffset);
void sub_08041EF0(void);

void sub_080386DC(void)
{
    volatile u16 z0;
    volatile u16 z1;
    s32 *p;
    u8 i;

    gUnk_03001930 = 0;
    gUnk_0300192C = 0;
    gUnk_03001C7C = 0;
    gUnk_0300197C = 0;
    z0 = 0;
    CpuSet(&z0, gPlayer, 0x010006E0);
    z1 = 0;
    CpuSet(&z1, gUnk_03001A54, 0x01000028);
    gUnk_03001924 = -1;
    gUnk_030019F0 = 0xFF;
    gUnk_03001970 = gUnk_030019EC = 0;
    if (gUnk_03000B80 == 4)
        gUnk_03001988 = 0x88;
    else
        gUnk_03001988 = 0x5A;
    gUnk_03001958 = 0;
    gUnk_03001A58 = 0x6400;
    gUnk_03001950 = gUnk_0300198C = 0;
    gUnk_030019FC = 0;
    gUnk_0300194C = 0;
    if (gUnk_030009C0 == 5 || gUnk_030009C0 == 6) {
        if (gUnk_030012F8 == 0) {
            p = gUnk_08B2D380[gUnk_03000B58 * 7 + ((gUnk_03000B74 + 1) >> 1)];
            if (*p < 0)
                sub_08034790(p + 1, (void *)0x02020000, 0);
            gUnk_030012F8 = 1;
        }
    } else if (gUnk_030009C0 == 2) {
        if (gUnk_030012F8 == 0) {
            p = gUnk_08B2CFD0[gUnk_03000B58];
            if (*p < 0)
                sub_08034790(p + 1, (void *)0x02020000, 0);
            gUnk_030012F8 = 1;
        }
    }
    gUnk_030019E8 = 0;
    gUnk_030019B0 = 0;
    gUnk_03001994 = 0;
    gUnk_0300199C = 0;
    sub_08042FB0(&gUnk_03001930, &gUnk_0300192C);
    gUnk_03000B6C = 0;
    if (!(gUnk_03000B90.x20 & 0xA)) {
        gUnk_03001A30[5] = 0;
        gUnk_03001A30[4] = 0;
        gUnk_03001A30[3] = 0;
        gUnk_03001A30[2] = 0;
        gUnk_03001A30[1] = 0;
        gUnk_03001A30[0] = 0;
    }
    sub_08057294();
    if (gUnk_030009C0 != 10) {
        if (gUnk_030009C0 == 5 || gUnk_030009C0 == 6)
            sub_0800ED18(&gUnk_03001930, &gUnk_0300192C);
        else
            sub_080091A8(&gUnk_03001930, &gUnk_0300192C);
        sub_08042508(&gUnk_03001930, &gUnk_0300192C);
        gUnk_03001724 = (s16)gUnk_030012A0 >> 1;
        gUnk_030012F4 = (s16)gUnk_03001710 >> 1;
    }
    gUnk_03001A70.x15 = 0;
    gUnk_03001A70.x17 = 0;
    gUnk_03001A70.x18 = 0;
    for (i = 0; i < 20; i++) {
        gPlayer[i].x98 = 0;
        gPlayer[i].x99 = 0;
        gPlayer[i].x35 = 0;
        gPlayer[i].x9C = -1;
        gPlayer[i].x46 = 0;
    }
    for (i = 0; i < 10; i++)
        gUnk_03001A10[i] = gUnk_030019C0[i] = 0;
    gUnk_03001944 = 0;
    gUnk_03001A3C = 0;
    gUnk_03001A4C = 0;
    gUnk_03001980 = 0;
    gUnk_030019A0 = gUnk_03001938 = 0;
    gUnk_03001A60 = 0;
    gUnk_03001A40 = 0;
    gUnk_030019A4 = 0;
    gUnk_03001A50 = 1;
    gUnk_03001978 = 0;
    gUnk_03001A24 = 1;
    gUnk_030019DC = 1;
    gUnk_0300196C = 1;
    gUnk_03001934 = -1;
    sub_08041EF0();
    gUnk_03000938 = 1;
    if (gUnk_03000B80 == 5)
        gUnk_03001A20 = 7;
    else
        gUnk_03001A20 = 0;
    gUnk_030019D8 = 0;
    gUnk_03001A38 = 0;
    gUnk_03001B60 = 0;
    gUnk_03001B68 = 0;
    gUnk_03001B74 = 0;
    gUnk_03001B5C = 0;
    gUnk_03001B64 = 0;
    gUnk_03001B50 = 0;
    gUnk_03001B70 = 0;
    gUnk_03001B58 = 0;
    gUnk_030019F8 = 0;
    gUnk_03001A2C = 0;
    gUnk_03001920 = 0;
    gUnk_03001960 = 0;
    gUnk_030019A8 = 0;
    if (gUnk_03000B90.x20 & 8) {
        gUnk_03001A1C = 0x400000;
        gUnk_03001A48 = 5;
    } else {
        gUnk_03001A1C = 0;
        gUnk_03001A48 = 0x12;
    }
    gUnk_03001A1C |= 0x800000;
}
