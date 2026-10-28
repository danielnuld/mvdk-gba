/* NONMATCHING: same size (7576 bytes) and block structure; what differs is register allocation and spills
 * (frame 0x84 vs ROM 0x94). ROM spills y + y0 of the first loop ([sp,#0x18]) and keeps xo in r4 and x in r8 there;
 * here xo is spilled and y + y0 sits in r8. In the second loop ROM adds (s16)xo as a reload-substituted constant 0
 * (`adds r4, r1, #0; adds r4, #0`) and does y += 8 as ((y << 16) + 0x80000) >> 16. Hoisted gUnk_03000A10 + K
 * addresses and the -0x100 vramOffset constant land in different registers (ROM: base + K via move2add, the
 * constant reloaded per use), so the x122 tails cross-jump at different points.
 * Round 18: two empty asm("") fillers at the end change the gcse hash-table size so the 7 hoisted y0 + K stack
 * temps get the ROM slot order (+8 .. +0x30, +0x38 highest; before, +0x38 was lowest); raw/normalised counts
 * unchanged (2405 / 1105): the frame is still 0x84 vs 0x94 (ROM spills y at [sp,#4] and the y + y0 temp of the
 * first loop at [sp,#0x18]; ROM first loop: xo r4, (s16)x r8, OAM base r5 = ip copy, DMA r6 = r8 copy, i sl).
 * The ROM second-loop xo substituted as constant 0 means that xo is its own single-set pseudo: block-scoped
 * `u16 xo` per section tried (first loop / second loop / 0x48 / 0): 4158, frame 0xE0 (vramOffset spilled, many
 * more temps): the sections must share the variable in some other way.
 * Round 19: second-loop `y += 8` written as `y = ((u32)(y << 16) + 0x80000) >> 16` gives the ROM's shifted add
 * (2405 -> 2391 raw, 1105 -> 1097 normalised; combine only distributes the shift over `plus` when written so).
 * First-loop xo in r4 with the in-place `lsls r4; asrs r4` (xo dead after the (s16) extension, the increment on
 * the extended value): `xo = (s16)xo + 8` in the header is CSE-identical to `xo += 8` (same code); a body-local
 * `s32 t = (s16)xo; ... xo = t + 8;` is worse (2711); `s16 xo` without casts 2491. Frame still 0x84. */
#include "player.h"

struct Hud {
    u8 pad_00[6];
    u8 x06[6];
    u8 pad_0C[0xD6 - 0xC];
    u8 xD6;
    u8 pad_D7[0xE4 - 0xD7];
    u32 xE4;
    u32 xE8;
    u32 xEC;
    u32 xF0;
    u32 xF4;
    u32 xF8;
    u32 xFC;
    u32 x100;
    u32 x104;
    u32 x108;
    u32 x10C;
    u32 x110;
    u32 x114;
    u32 x118;
    u32 x11C;
    u8 x120;
    u8 x121;
    u8 x122;
    u8 x123;
    u8 x124;
};

struct Unk03000B90 {
    u8 pad_00[0x20];
    u32 x20;
};

extern struct Hud gUnk_03000A10;
extern s8 gUnk_03000B74;
extern s8 gUnk_03000B80;
extern struct Unk03000B90 gUnk_03000B90;
extern s8 gUnk_03000B58;
extern s8 gUnk_03000BB4;
extern s8 gUnk_03000BF0;
extern s8 gUnk_03000BF8;
extern struct OamData gUnk_03000EA0[];

extern u8 gUnk_082ECF94[];
extern u8 gUnk_082ECF9C[];
extern u8 gUnk_082ED5BC[];
extern u8 gUnk_082ED5C4[];
extern u8 gUnk_082ED668[];
extern u8 gUnk_082ED670[];
extern u8 gUnk_082ED794[];
extern u8 gUnk_082ED79C[];
extern u8 gUnk_082ED9EC[];
extern u8 gUnk_082ED9F4[];
extern u8 gUnk_082EDB18[];
extern u8 gUnk_082EDB20[];
extern u8 gUnk_082EDC44[];
extern u8 gUnk_082EDC4C[];
extern u8 gUnk_082EE074[];
extern u8 gUnk_082EE07C[];
extern u8 gUnk_082EE120[];
extern u8 gUnk_082EE128[];
extern u8 gUnk_082EE18C[];
extern u8 gUnk_082EE25C[];
extern u8 gUnk_082EE264[];
extern u8 gUnk_082EE4AC[];
extern u8 gUnk_082EE4B4[];
extern u8 gUnk_082EE94C[];
extern u8 gUnk_082EE954[];
extern u8 gUnk_082EEB9C[];
extern u8 gUnk_082EEBA4[];
extern u8 gUnk_082EEDEC[];
extern u8 gUnk_082EEDF4[];
extern u8 gUnk_082EF62C[];
extern u8 gUnk_082EF634[];
extern u8 gUnk_082EF77C[];
extern u8 gUnk_082EF784[];
extern u8 gUnk_082EF924[];
extern u8 gUnk_082EF92C[];
extern u8 gUnk_082EFB50[];
extern u8 gUnk_082EFB58[];
extern u8 gUnk_082EFBFC[];
extern u8 gUnk_082EFC68[];
extern u8 gUnk_082EFCB4[];
extern u8 gUnk_082EFDAC[];
extern u8 gUnk_082EFDF8[];
extern u8 gUnk_082EFE44[];
extern u8 gUnk_082EFE90[];
extern u8 gUnk_082EFF24[];
extern u8 gUnk_082EFF2C[];
extern u8 gUnk_082EFF4C[];
extern u8 gUnk_082EFF6C[];
extern u8 gUnk_082F01B0[];
extern u8 gUnk_082F033C[];
extern u8 gUnk_082F043C[];
extern u8 gUnk_082F0444[];
extern u8 gUnk_082F0768[];
extern u8 gUnk_082F07B4[];
extern u8 gUnk_082F0800[];
extern u8 gUnk_082F084C[];
extern u8 gUnk_082F0944[];

s32 sub_0800FCE4(s32 a, s32 b, s32 c);

#define DMA3_SET(src, dst, ctrl)                        \
    {                                                   \
        volatile u32 *dma = (volatile u32 *)0x040000D4; \
        dma[0] = (u32)(src);                            \
        dma[1] = (u32)(dst);                            \
        dma[2] = (ctrl);                                \
        dma[2];                                         \
    }

#define OAM gUnk_03000EA0[*oamIndex]

/* tiles taken from the top of the sprite VRAM: n tiles of 32 bytes */
#define LOAD(src, n)                                                    \
    *tileNum -= (n);                                                    \
    *vramOffset -= (n) * 32;                                            \
    DMA3_SET(src, 0x06010000 + *vramOffset, 0x84000000 | ((n) * 8));

#define OBJ(src, X, Y)                                                  \
    DMA3_SET(src, &OAM, 0x84000002);                                    \
    OAM.x = X;                                                          \
    OAM.y = Y;

void sub_0800CF44(u16 *oamIndex, u16 *tileNum, u16 *vramOffset)
{
    s16 x = 0x48;
    s16 y0 = 0x30;
    u16 y;
    s32 n;
    u16 i;
    s32 d;
    u16 xo;

    if (gUnk_03000A10.xD6 == 0)
        return;

    n = gUnk_03000B74;
    if (gUnk_03000B80 == 0) {
        n >>= 1;
        if (gUnk_03000B90.x20 & 2)
            n = 7;
    }
    if (sub_0800FCE4(gUnk_03000B80, gUnk_03000B58, n) != 0) {
        LOAD(gUnk_082F0444 + gUnk_03000A10.x124 * 0x80, 4);
        OBJ(gUnk_082F043C, x + 0x4D, y0 + 6);
        OAM.tileNum += *tileNum;
        OAM.paletteNum = 10;
        (*oamIndex)++;
    }

    y = 0;
    OBJ(gUnk_082F0768, x, y + y0);
    OAM.tileNum = gUnk_03000A10.xEC;
    OAM.paletteNum = 6;
    (*oamIndex)++;
    OBJ(gUnk_082F07B4, x + 8, y + y0);
    OAM.tileNum = gUnk_03000A10.xF0;
    OAM.paletteNum = 6;
    (*oamIndex)++;
    for (xo = 0x10, i = 0; i < 8; xo += 8, i++) {
        OBJ(gUnk_082F0800, (s16)xo + x, y + y0);
        OAM.tileNum = gUnk_03000A10.xF4;
        OAM.paletteNum = 6;
        (*oamIndex)++;
    }
    OBJ(gUnk_082F084C, (s16)xo + x, y + y0);
    OAM.tileNum = gUnk_03000A10.xF8;
    OAM.paletteNum = 6;
    (*oamIndex)++;
    xo += 8;
    OBJ(gUnk_082F0768, (s16)xo + x, y + y0);
    OAM.tileNum = gUnk_03000A10.xEC;
    OAM.paletteNum = 6;
    OAM.hFlip = 1;
    (*oamIndex)++;

    y = 8;
    xo = 0;
    for (i = 0; i < 6; y = ((u32)(y << 16) + 0x80000) >> 16, i++) {
        OBJ(gUnk_082EFCB4, x + (s16)xo, y + y0);
        OAM.tileNum = gUnk_03000A10.xE8;
        OAM.paletteNum = 6;
        (*oamIndex)++;
        OBJ(gUnk_082EFCB4, x + (s16)xo + 0x58, y + y0);
        OAM.tileNum = gUnk_03000A10.xE8;
        OAM.paletteNum = 6;
        OAM.hFlip = 1;
        (*oamIndex)++;
    }

    y = 8;
    OBJ(gUnk_082EFDAC, x + 8, y + y0);
    OAM.tileNum = gUnk_03000A10.xFC;
    OAM.paletteNum = 6;
    (*oamIndex)++;
    OBJ(gUnk_082F0944, x + 0x10, y + y0);
    OAM.tileNum = gUnk_03000A10.x11C;
    OAM.paletteNum = 6;
    (*oamIndex)++;
    OBJ(gUnk_082EFBFC, x + 0x18, y + y0);
    OAM.tileNum = gUnk_03000A10.x110;
    OAM.paletteNum = 6;
    (*oamIndex)++;
    xo = 0x48;
    if (gUnk_03000B80 == 1 && (gUnk_03000B90.x20 & 2)) {
        LOAD(gUnk_082EFF2C, 1);
        OBJ(gUnk_082EFF24, (s16)xo + x, y + y0);
        OAM.tileNum += *tileNum;
        OAM.paletteNum = 6;
    } else {
        OBJ(gUnk_082F0944, (s16)xo + x, y + y0);
        OAM.tileNum = gUnk_03000A10.x11C;
        OAM.paletteNum = 6;
    }
    (*oamIndex)++;
    OBJ(gUnk_082EFDF8, x + 0x50, y + y0);
    OAM.tileNum = gUnk_03000A10.x100;
    OAM.paletteNum = 6;
    (*oamIndex)++;
    OBJ(gUnk_082EE18C, x + 8, y0 + 0x10);
    OAM.tileNum = gUnk_03000A10.x10C;
    OAM.paletteNum = 6;
    (*oamIndex)++;
    OBJ(gUnk_082EFE44, x + 8, y0 + 0x18);
    OAM.tileNum = gUnk_03000A10.x104;
    OAM.paletteNum = 6;
    (*oamIndex)++;
    OBJ(gUnk_082EFE90, x + 0x50, y0 + 0x18);
    OAM.tileNum = gUnk_03000A10.x108;
    OAM.paletteNum = 6;
    (*oamIndex)++;
    OBJ(gUnk_082F033C, x + 8, y0 + 0x20);
    OAM.tileNum = gUnk_03000A10.x118;
    OAM.paletteNum = 6;
    (*oamIndex)++;
    OBJ(gUnk_082F033C, x + 8, y0 + 0x28);
    OAM.tileNum = gUnk_03000A10.x118;
    OAM.paletteNum = 6;
    (*oamIndex)++;
    OBJ(gUnk_082F033C, x + 0x10, y0 + 0x28);
    OAM.tileNum = gUnk_03000A10.x118;
    OAM.paletteNum = 6;
    (*oamIndex)++;
    OBJ(gUnk_082F033C, x + 0x50, y0 + 0x20);
    OAM.tileNum = gUnk_03000A10.x118;
    OAM.paletteNum = 6;
    (*oamIndex)++;
    OBJ(gUnk_082F033C, x + 0x48, y0 + 0x28);
    OAM.tileNum = gUnk_03000A10.x118;
    OAM.paletteNum = 6;
    (*oamIndex)++;
    OBJ(gUnk_082F033C, x + 0x50, y0 + 0x28);
    OAM.tileNum = gUnk_03000A10.x118;
    OAM.paletteNum = 6;
    (*oamIndex)++;
    OBJ(gUnk_082EFC68, x, y0 + 0x38);
    OAM.tileNum = gUnk_03000A10.xE4;
    OAM.paletteNum = 6;
    (*oamIndex)++;
    OBJ(gUnk_082EFC68, x + 0x58, y0 + 0x38);
    OAM.tileNum = gUnk_03000A10.xE4;
    OAM.paletteNum = 6;
    OAM.hFlip = 1;
    (*oamIndex)++;

    y = 0x10;
    for (i = 0; i < 6; i++) {
        OBJ(gUnk_082F01B0, x + 0x28 + i * 8, y + y0);
        OAM.tileNum = gUnk_03000A10.x06[5 - i] + gUnk_03000A10.x114;
        OAM.paletteNum = 6;
        (*oamIndex)++;
    }

    xo = 0;
    if (gUnk_03000B80 == 4 || gUnk_03000B80 == 5) {
        LOAD(gUnk_082EFB58, 4);
        OBJ(gUnk_082EFB50, x + (s16)xo + 0x28, y0 + 8);
        OAM.tileNum += *tileNum;
        OAM.paletteNum = 6;
        (*oamIndex)++;
        OBJ(gUnk_082F0944, x + (s16)xo + 0x40, y0 + 8);
        OAM.tileNum = gUnk_03000A10.x11C;
        OAM.paletteNum = 6;
    } else {
        if (gUnk_03000BB4 != 0)
            n = 7;
        else if (gUnk_03000B80 == 0 || gUnk_03000B80 == 1)
            n = gUnk_03000BF0;
        else
            n = 6;
        y = 8;
        LOAD(gUnk_082EF92C + n * 0x40, 2);
        OBJ(gUnk_082EF924, x + 0x28, y + y0);
        OAM.tileNum += *tileNum;
        OAM.paletteNum = 6;
        (*oamIndex)++;
        if (gUnk_03000BB4 != 0) {
            if (gUnk_03000BF8 + 1 < 10) {
                d = gUnk_03000BF8 + 1;
                OBJ(gUnk_082F0944, x + 0x40, y + y0);
                OAM.tileNum = gUnk_03000A10.x11C;
                OAM.paletteNum = 6;
                (*oamIndex)++;
            } else {
                d = 1;
                LOAD(gUnk_082ECF9C + ((gUnk_03000BF8 - 9) << 5), 1);
                OBJ(gUnk_082ECF94, x + 0x40, y + y0);
                OAM.tileNum += *tileNum;
                OAM.paletteNum = 6;
                (*oamIndex)++;
            }
        } else if (gUnk_03000B90.x20 & 2) {
            d = 10;
            LOAD(gUnk_082EFF4C, 1);
            OBJ(gUnk_082EFF24, x + 0x40, y + y0);
            OAM.tileNum += *tileNum;
            OAM.paletteNum = 6;
            (*oamIndex)++;
        } else if (gUnk_03000B90.x20 & 1) {
            d = 11;
            LOAD(gUnk_082EFF6C, 1);
            OBJ(gUnk_082EFF24, x + 0x40, y + y0);
            OAM.tileNum += *tileNum;
            OAM.paletteNum = 6;
            (*oamIndex)++;
        } else if (gUnk_03000B80 == 0) {
            d = (gUnk_03000BF8 >> 1) + 1;
            LOAD(gUnk_082ED5C4 + (gUnk_03000BF8 & 1) * 0x40, 2);
            OBJ(gUnk_082ED5BC, x + 0x40, y + y0);
            OAM.tileNum += *tileNum;
            OAM.paletteNum = 6;
            (*oamIndex)++;
        } else if (gUnk_03000B80 == 1) {
            d = gUnk_03000BF8 + 1;
            LOAD(gUnk_082EFF2C, 1);
            OBJ(gUnk_082EFF24, x + 0x40, y + y0);
            OAM.tileNum += *tileNum;
            OAM.paletteNum = 6;
            (*oamIndex)++;
        } else if (gUnk_03000B80 == 2) {
            d = gUnk_03000BF0 + 1;
            OBJ(gUnk_082F0944, x + 0x40, y + y0);
            OAM.tileNum = gUnk_03000A10.x11C;
            OAM.paletteNum = 6;
            (*oamIndex)++;
        } else {
            if (gUnk_03000BF0 + 7 < 10) {
                d = gUnk_03000BF0 + 7;
                OBJ(gUnk_082F0944, x + 0x40, y + y0);
                OAM.tileNum = gUnk_03000A10.x11C;
                OAM.paletteNum = 6;
                (*oamIndex)++;
            } else {
                d = 1;
                LOAD(gUnk_082ECF9C + ((gUnk_03000BF0 - 3) << 5), 1);
                OBJ(gUnk_082ECF94, x + 0x40, y + y0);
                OAM.tileNum += *tileNum;
                OAM.paletteNum = 6;
                (*oamIndex)++;
            }
        }
        LOAD(gUnk_082ECF9C + d * 0x20, 1);
        OBJ(gUnk_082ECF94, x + 0x38, y + y0);
        OAM.tileNum += *tileNum;
        OAM.paletteNum = 6;
    }
    (*oamIndex)++;

    if (gUnk_03000A10.x122 == 0) {
        LOAD(gUnk_082EE264 + gUnk_03000A10.x121 * 0x100, 8);
        OBJ(gUnk_082EE25C, x + 0x10, y0 + 0x18);
        OAM.tileNum += *tileNum;
        OAM.paletteNum = 6;
        (*oamIndex)++;
        LOAD(gUnk_082EE4B4 + gUnk_03000A10.x121 * 0x100, 8);
        OBJ(gUnk_082EE4AC, x + 0x30, y0 + 0x18);
    } else {
        LOAD(gUnk_082ED670, 8);
        OBJ(gUnk_082ED668, x + 0x10, y0 + 0x18);
        OAM.tileNum += *tileNum;
        OAM.paletteNum = 6;
        (*oamIndex)++;
        LOAD(gUnk_082ED79C, 8);
        OBJ(gUnk_082ED794, x + 0x30, y0 + 0x18);
    }
    OAM.tileNum += *tileNum;
    OAM.paletteNum = 6;
    (*oamIndex)++;

    if (gUnk_03000A10.x122 == 1) {
        LOAD(gUnk_082EF634 + gUnk_03000A10.x121 * 0x80, 4);
        OBJ(gUnk_082EF62C, x + 0x18, y0 + 0x28);
        OAM.tileNum += *tileNum;
        OAM.paletteNum = 6;
        (*oamIndex)++;
        LOAD(gUnk_082EF784 + gUnk_03000A10.x121 * 0x40, 2);
        OBJ(gUnk_082EF77C, x + 0x38, y0 + 0x28);
    } else {
        LOAD(gUnk_082EE07C, 4);
        OBJ(gUnk_082EE074, x + 0x18, y0 + 0x28);
        OAM.tileNum += *tileNum;
        OAM.paletteNum = 6;
        (*oamIndex)++;
        LOAD(gUnk_082EE128, 2);
        OBJ(gUnk_082EE120, x + 0x38, y0 + 0x28);
    }
    OAM.tileNum += *tileNum;
    OAM.paletteNum = 6;
    (*oamIndex)++;

    if (gUnk_03000A10.x122 == 2) {
        LOAD(gUnk_082EE954 + gUnk_03000A10.x121 * 0x100, 8);
        OBJ(gUnk_082EE94C, x + 8, y0 + 0x30);
        OAM.tileNum += *tileNum;
        OAM.paletteNum = 6;
        (*oamIndex)++;
        LOAD(gUnk_082EEBA4 + gUnk_03000A10.x121 * 0x100, 8);
        OBJ(gUnk_082EEB9C, x + 0x28, y0 + 0x30);
        OAM.tileNum += *tileNum;
        OAM.paletteNum = 6;
        (*oamIndex)++;
        LOAD(gUnk_082EEDF4 + gUnk_03000A10.x121 * 0x80, 4);
        OBJ(gUnk_082EEDEC, x + 0x48, y0 + 0x30);
    } else {
        LOAD(gUnk_082ED9F4, 8);
        OBJ(gUnk_082ED9EC, x + 8, y0 + 0x30);
        OAM.tileNum += *tileNum;
        OAM.paletteNum = 6;
        (*oamIndex)++;
        LOAD(gUnk_082EDB20, 8);
        OBJ(gUnk_082EDB18, x + 0x28, y0 + 0x30);
        OAM.tileNum += *tileNum;
        OAM.paletteNum = 6;
        (*oamIndex)++;
        LOAD(gUnk_082EDC4C, 4);
        OBJ(gUnk_082EDC44, x + 0x48, y0 + 0x30);
    }
    OAM.tileNum += *tileNum;
    OAM.paletteNum = 6;
    (*oamIndex)++;
    asm("");
    asm("");
}
