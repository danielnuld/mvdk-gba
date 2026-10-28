/* Round 19 (792 -> 726 raw): rewritten in the sub_0800ED18 shape (DMA3_SET macro storing src first, per-macro
 * dma pointer, b1 = *b after the first DMA and `*b = b1 + K` cumulative, n = *a, (u16)(n + K) fields). The ROM's
 * 0x84000000 pseudo is `ctl = 0x84; asm("" : "+r"(ctl)); ctl <<= 24;` set between the 2nd DMA's dst and count:
 * without the asm cse folds ctl into a REG_EQUIV constant (rematerialised movs/lsls, never `ldr [sp]`); opaque,
 * `ctl + 0x20` stays adds (cost 4 < pool 12) and `ctl | 8` / `ctl | 0x58` stay orrs (cost 10 < 12); the 0x200 and
 * 0x40 counts are plain constants (0x84000080 reloaded from the pool, 0x84000010 in r5). asm("" :: "g"(ctl)) at
 * the end lowers ctl under C10/Q in local-alloc: ctl spilled to [sp], a sl, n r8, zero sb as in the ROM.
 * Left: the VRAM symbol 0x06010000 is one block-0 pseudo in r3 here (ROM: reloaded from the pool per DMA into
 * r1/r3 as free, inherited at DMAs 6->7 and 20->21); `u8 *v6 = gUnk_06010000` with or without asm "g" takes sl
 * (`add r0, sl`, 894); `0x06010000 + *b` as an int 950. With S in r3 the field-store `mov rX, ip` copies all use
 * r1 and everything after is renamed (~700 lines). */
#include "global.h"

struct Unk03000A10 {
    u8 pad00[0x14];
    u32 x14;
    u32 x18;
    u32 x1C;
    u32 x20;
    u32 x24;
    u32 x28;
    u32 x2C;
    u8 x30;
    u8 pad31;
    u8 x32;
    u8 x33;
    u8 pad34[5];
    u8 x39;
    u8 pad3A[0xA];
    u8 x44;
    u8 pad45[3];
    u32 x48;
    u32 x4C;
    u32 x50;
    u8 pad54[8];
    u32 x5C;
    u8 x60;
    u8 x61;
    u8 x62;
    u8 x63[6];
    u8 x69[6];
    u8 x6F[6];
    u8 x75[6];
    u8 pad7B[3];
    u8 x7E;
    u8 x7F;
    u16 x80;
    u8 pad82[0x1A];
    u32 x9C[6];
    u16 xB4;
    u8 xB6;
    u8 xB7;
    u8 xB8;
    u8 xB9;
    u8 xBA;
    u8 xBB;
    u8 xBC;
    u8 xBD;
    u8 xBE;
    u8 padBF[0xD];
    u8 xCC;
    u8 padCD;
    u8 xCE;
    u8 xCF;
    u16 xD0;
    u16 xD2;
    u8 xD4;
    u8 xD5;
    u8 xD6;
    u8 xD7;
    u8 xD8;
    u8 padD9[3];
    u32 xDC;
    const u8 *xE0;
    u32 xE4[15];
    u8 pad120[3];
    u8 x123;
    u8 x124;
};

struct Unk03000B90 {
    u8 pad[0x20];
    u32 x20;
};

extern struct Unk03000A10 gUnk_03000A10;
extern struct Unk03000B90 gUnk_03000B90;
extern u8 gUnk_06010000[];
extern s8 gUnk_03000B80;
extern u32 gUnk_03001938;
extern const u8 gUnk_082EBC34[];
extern const u8 gUnk_082EAE80[];
extern const u8 gUnk_082F0BE4[];
extern const u8 gUnk_082E84DC[];
extern const u8 gUnk_082E8A58[];
extern const u8 gUnk_082F0CFC[];
extern const u8 gUnk_082F0C90[];
extern const u8 gUnk_082EFC70[];
extern const u8 gUnk_082EFCBC[];
extern const u8 gUnk_082F0770[];
extern const u8 gUnk_082F07BC[];
extern const u8 gUnk_082F0808[];
extern const u8 gUnk_082F0854[];
extern const u8 gUnk_082EFDB4[];
extern const u8 gUnk_082EFE00[];
extern const u8 gUnk_082EFE4C[];
extern const u8 gUnk_082EFE98[];
extern const u8 gUnk_082EE194[];
extern const u8 gUnk_082EFC04[];
extern const u8 gUnk_082F01B8[];
extern const u8 gUnk_082F0344[];
extern const u8 gUnk_082F094C[];
extern const u8 gUnk_082EB118[];
extern const u8 gUnk_08514014[];
extern const u8 gUnk_082F8F0C[];
extern const u8 gUnk_082EC2E0[];
extern const u8 gUnk_082E8EA8[];
extern const u8 gUnk_082E92C8[];


#define DMA3_SET(src, dst, ctrl)                        \
    {                                                   \
        u32 s_ = (u32)(src);                            \
        volatile u32 *dma = (volatile u32 *)0x040000D4; \
        dma[0] = s_;                                    \
        dma[1] = (u32)(dst);                            \
        dma[2] = (ctrl);                                \
        dma[2];                                         \
    }
#define STEP(src, ctrl, boff, field, aoff) \
    DMA3_SET(src, gUnk_06010000 + *b, ctrl);          \
    *b = b1 + (boff);                      \
    gUnk_03000A10.field = (u16)(n + (aoff))

void sub_080091A8(u16 *a, u16 *b)
{
    u16 n;
    u16 i;
    s32 b1, b2, n2;
    u32 ctl;

    gUnk_03000A10.x30 = 1;
    gUnk_03000A10.xB6 = 0;
    gUnk_03000A10.x39 = 0;
    gUnk_03000A10.x44 = 0;
    gUnk_03000A10.x32 = 0;
    gUnk_03000A10.x33 = 1;
    gUnk_03000A10.xCC = 0;
    gUnk_03000A10.xD6 = 0;
    gUnk_03000A10.x14 = *a;
    DMA3_SET(gUnk_082EBC34, gUnk_06010000 + *b, 0x84000080);
    b1 = *b;
    *b = b1 + 0x200;
    n = *a;
    gUnk_03000A10.x18 = (u16)(n + 0x10);
    {
        volatile u32 *dma = (volatile u32 *)0x040000D4;
        dma[0] = (u32)gUnk_082EAE80;
        dma[1] = (u32)(gUnk_06010000 + *b);
        ctl = 0x84; asm("" : "+r"(ctl));
        ctl <<= 24;
        dma[2] = ctl + 0x20;
        dma[2];
    }
    *b = b1 + 0x280;
    gUnk_03000A10.x24 = (u16)(n + 0x14);
    STEP(gUnk_082F0BE4, ctl + 0x20, 0x300, x28, 0x18);
    STEP(gUnk_082E84DC, 0x84000080, 0x500, x2C, 0x28);
    STEP(gUnk_082E8A58, 0x84000080, 0x700, x1C, 0x38);
    STEP(gUnk_082F0CFC, ctl + 0x20, 0x780, x20, 0x3C);
    STEP(gUnk_082F0C90, 0x84000010, 0x7C0, xE4[0], 0x3E);
    STEP(gUnk_082EFC70, ctl | 8, 0x7E0, xE4[1], 0x3F);
    STEP(gUnk_082EFCBC, ctl | 8, 0x800, xE4[2], 0x40);
    STEP(gUnk_082F0770, ctl | 8, 0x820, xE4[3], 0x41);
    STEP(gUnk_082F07BC, ctl | 8, 0x840, xE4[4], 0x42);
    STEP(gUnk_082F0808, ctl | 8, 0x860, xE4[5], 0x43);
    STEP(gUnk_082F0854, ctl | 8, 0x880, xE4[6], 0x44);
    STEP(gUnk_082EFDB4, ctl | 8, 0x8A0, xE4[7], 0x45);
    STEP(gUnk_082EFE00, ctl | 8, 0x8C0, xE4[8], 0x46);
    STEP(gUnk_082EFE4C, ctl | 8, 0x8E0, xE4[9], 0x47);
    STEP(gUnk_082EFE98, ctl | 8, 0x900, xE4[10], 0x48);
    STEP(gUnk_082EE194, ctl + 0x20, 0x980, xE4[11], 0x4C);
    STEP(gUnk_082EFC04, 0x84000010, 0x9C0, xE4[12], 0x4E);
    STEP(gUnk_082F01B8, ctl | 0x58, 0xB20, xE4[13], 0x59);
    STEP(gUnk_082F0344, ctl | 8, 0xB40, xE4[14], 0x5A);
    DMA3_SET(gUnk_082F094C, gUnk_06010000 + *b, ctl | 8);
    *b = b1 + 0xB60;
    *a = n + 0x5B;
    gUnk_03000A10.x123 = 0;
    gUnk_03000A10.x124 = 0;
    gUnk_03000A10.xD7 = 3;
    gUnk_03000A10.xD8 = 0;
    gUnk_03000A10.xDC = 0;
    gUnk_03000A10.xE0 = gUnk_082EB118;
    if (gUnk_03000B80 == 4) {
        gUnk_03000A10.xCE = 0;
        gUnk_03000A10.xCF = 0;
        gUnk_03000A10.xD0 = 0;
        gUnk_03000A10.xD2 = 0;
        gUnk_03000A10.xD4 = 0;
        gUnk_03000A10.xD5 = 0;
    }
    if (!(gUnk_03000B90.x20 & 3)) {
        gUnk_03000A10.x48 = *a;
        if (gUnk_03000B90.x20 & 8) {
            DMA3_SET(gUnk_08514014, gUnk_06010000 + *b, 0x84000080);
            *b += 0x200;
            *a += 0x10;
        } else {
            DMA3_SET(gUnk_082F8F0C, gUnk_06010000 + *b, 0x84000080);
            *b += 0x200;
            *a += 0x10;
        }
    } else if (gUnk_03000B90.x20 & 1) {
        gUnk_03000A10.xB7 = 0;
        gUnk_03000A10.xB8 = 0;
        gUnk_03000A10.xB9 = 0;
        gUnk_03000A10.xBC = 0;
        gUnk_03000A10.xBA = 0;
        gUnk_03000A10.xBD = 0;
        gUnk_03000A10.xBB = 0;
        gUnk_03000A10.xBE = 0;
        gUnk_03000A10.x61 = 0;
        gUnk_03000A10.x60 = 6;
        for (i = 0; i < 6; i++) {
            gUnk_03000A10.x63[i] = 0;
            gUnk_03000A10.x69[i] = 0;
            gUnk_03000A10.x9C[i] = 0x101;
        }
        gUnk_03000A10.x4C = *a;
        DMA3_SET(gUnk_082EC2E0, gUnk_06010000 + *b, 0x840000C0);
        *b += 0x300;
        *a += 0x18;
    } else if (gUnk_03000B90.x20 & 2) {
        gUnk_03000A10.x61 = 0;
        gUnk_03000A10.x62 = 0;
        gUnk_03000A10.x7F = 0;
        gUnk_03000A10.x7E = 0;
        gUnk_03000A10.x80 = 0;
        gUnk_03001938 &= ~0x20000;
        for (i = 0; i < 6; i++) {
            gUnk_03000A10.x63[i] = 0;
            gUnk_03000A10.x69[i] = 0;
            gUnk_03000A10.x6F[i] = 0;
            gUnk_03000A10.x75[i] = 0;
            gUnk_03000A10.x9C[i] = 0x101;
        }
        gUnk_03000A10.xB4 = 0;
        gUnk_03000A10.x4C = *a;
        DMA3_SET(gUnk_082EC2E0, gUnk_06010000 + *b, 0x840000C0);
        b2 = *b;
        *b = b2 + 0x300;
        n2 = *a;
        gUnk_03000A10.x50 = (u16)(n2 + 0x18);
        DMA3_SET(gUnk_082E8EA8, gUnk_06010000 + *b, 0x84000080);
        *b = b2 + 0x500;
        gUnk_03000A10.x5C = (u16)(n2 + 0x28);
        DMA3_SET(gUnk_082E92C8, gUnk_06010000 + *b, 0x84000080);
        *b = b2 + 0x700;
        *a = n2 + 0x38;
    }
    asm("" :: "g"(ctl));
}
