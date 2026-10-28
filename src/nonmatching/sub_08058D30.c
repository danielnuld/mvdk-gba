/* NONMATCHING: writing the last sprite (tail) in both arms like sub_0805DB44 fixed the param/dy registers (525 -> 98 diff lines). Left: ROM keeps the shared 0x84000020 ctrl pseudo in r8 (first made by adds r2,#0x1e from 0x84000002, reload_cse_move2add) and gUnk_0865732C rematerialized; ours local-allocs the ctrl constant (one block), it gets spilled to its REG_EQUIV and reloaded from the pool, and keeps gUnk_0865732C in sb Round 9 (-dl): ctrl (pseudo 86, 4 refs over 268 insns) loses local-alloc to the gUnk_0865732C pseudo (4 refs over 250). Tried with no effect: gUnk_06010000[] for the VRAM base, a ctrl variable set in the 2nd DMA (or at the top, or re-set in each), ctrl += 0x1E from 0x84000002, * 0x400, a function-scope dma pointer; worse: do { } while (0) around any DMA, the macro or the ctrl set (300-600).
 * Round 10: an aliased extern (`extern const u8 gUnk_0865732Cb[] asm("gUnk_0865732C");`) for the 2nd or 3rd sprite's
 * source makes ctrl global as in the ROM (r8, built by adds r2,#0x1e, 0865732C reloaded each time) but swaps dy and the
 * gUnk_030003EC address (ours sb/sl, ROM sl/sb) and the 086573AC/06010000 low registers: 146; do-while on the .y lines,
 * dy as s16/s32/u32, .LCn pad inlines and a greedy do-while pass on it gave nothing.
 * Round 12 (98 -> 54): `u32 ctrl` set right after the first DMA, kept live there by an empty asm("" :: "r"(ctrl)), used
 * by the three 0x84000020 DMAs: ctrl is now a global pseudo in r8 as in the ROM, but loaded from the pool (`ldr r3;
 * mov r8, r3`) where the ROM builds it with `adds r2, #0x1e` (reload_cse_move2add of a reload into r2), and
 * gUnk_0865732C still stays in sb (ROM: reloaded each time, sb = &gUnk_030003EC). Without the asm, ctrl assigned
 * in the call, an address-taken label anywhere + asm later, or the aliased extern on top (106): no better.
 * Round 13: in the ROM all the DMA constants are reloads in round-robin order (src2 r3, base r1, ctrl r2 -> adds r2,#0x1e via move2add); ours local-allocs src2 (gUnk_086573AC) to r0, so the round-robin is off by one. Writing DMA2 out with `ctrl = 0x84000020; asm("" :: "r"(ctrl)); dma[2] = ctrl;` puts the ctrl set where the ROM has it (60). A function-scope src2 pointer gets a register (70); aliased extern again 146.
 */
#include "player.h"

extern s32 gUnk_030009C4;
extern u32 gUnk_030019A0;
extern struct Player *gUnk_03001C78;
extern struct Player *gUnk_030019AC;
extern struct OamData gUnk_03000EA0[];
extern s32 gUnk_030003E8;
extern s32 gUnk_030003EC;
extern s32 gUnk_030003E4;
extern s16 gUnk_030003DE;
extern s16 gUnk_030012A0;
extern s16 gUnk_03001710;
extern u8 gUnk_030003C8;
extern const u8 gUnk_08657324[];
extern const u8 gUnk_0865732C[];
extern const u8 gUnk_086573AC[];
extern const u8 gUnk_0854337C[];
extern const u8 gUnk_08543384[];
extern const u8 gUnk_0851F560[];
extern const u8 gUnk_0851F568[];

#define DMA3_SET(src, dst, ctrl)                        \
    {                                                   \
        volatile u32 *dma = (volatile u32 *)0x040000D4; \
        dma[0] = (u32)(src);                            \
        dma[1] = (u32)(dst);                            \
        dma[2] = (ctrl);                                \
        dma[2];                                         \
    }

void sub_08058D30(u16 *oamIndex, u16 *tileNum, u16 *vramOffset)
{
    u16 dy = 0xFFED;
    u32 ctrl;

    if (gUnk_030009C4 == 0x1F && !(gUnk_030019A0 & 0x10000000))
        return;
    if (gUnk_03001C78->x04 == 8 && gUnk_03001C78->x54 > 0x1B) {
        if (gUnk_03001C78->x54 <= 0x1F)
            dy = 0xFFF4;
        else if (gUnk_03001C78->x54 <= 0x25)
            dy = 0;
        else if (gUnk_03001C78->x54 <= 0x29)
            dy = 0xFFF1;
        else if (gUnk_03001C78->x54 <= 0x2D)
            dy = 0xFFF2;
    }


    DMA3_SET(gUnk_08657324, &gUnk_03000EA0[*oamIndex], 0x84000002);
    ctrl = 0x84000020;
    asm("" :: "r"(ctrl));

    DMA3_SET(gUnk_086573AC, 0x06010000 + *vramOffset, ctrl);

    gUnk_03000EA0[*oamIndex].tileNum += *tileNum;

    gUnk_03000EA0[*oamIndex].x = gUnk_030003E8 - (gUnk_030012A0 >> 1) + 0x35;

    gUnk_03000EA0[*oamIndex].y = gUnk_030003EC - (gUnk_03001710 >> 1) + dy;

    (*oamIndex)++;

    *tileNum += 4;

    *vramOffset += 0x80;


    DMA3_SET(gUnk_08657324, &gUnk_03000EA0[*oamIndex], 0x84000002);

    DMA3_SET(gUnk_0865732C, 0x06010000 + *vramOffset, ctrl);

    gUnk_03000EA0[*oamIndex].tileNum += *tileNum;

    gUnk_03000EA0[*oamIndex].x = gUnk_030003E8 - (gUnk_030012A0 >> 1) + 0x35;

    gUnk_03000EA0[*oamIndex].y = gUnk_030003EC - (gUnk_03001710 >> 1) - 0x20 + dy;

    (*oamIndex)++;

    *tileNum += 4;

    *vramOffset += 0x80;


    DMA3_SET(gUnk_08657324, &gUnk_03000EA0[*oamIndex], 0x84000002);

    DMA3_SET(gUnk_0865732C, 0x06010000 + *vramOffset, ctrl);

    gUnk_03000EA0[*oamIndex].tileNum += *tileNum;

    gUnk_03000EA0[*oamIndex].x = gUnk_030003E8 - (gUnk_030012A0 >> 1) + 0x35;

    gUnk_03000EA0[*oamIndex].y = gUnk_030003EC - (gUnk_03001710 >> 1) - 0x40 + dy;

    (*oamIndex)++;

    *tileNum += 4;

    *vramOffset += 0x80;


    if (gUnk_030003C8 == 1) {
        DMA3_SET(gUnk_0854337C, &gUnk_03000EA0[*oamIndex], 0x84000002);
        DMA3_SET(gUnk_08543384 + (gUnk_030003DE << 10), 0x06010000 + *vramOffset, 0x84000100);
        gUnk_03000EA0[*oamIndex].tileNum += *tileNum;
        gUnk_03000EA0[*oamIndex].hFlip = 1;
        gUnk_03000EA0[*oamIndex].paletteNum = 0;
        gUnk_03000EA0[*oamIndex].x = (gUnk_030003E4 >> 8) - (gUnk_030012A0 >> 1);
        gUnk_03000EA0[*oamIndex].y = (gUnk_030019AC->y >> 8) - (gUnk_03001710 >> 1);
        (*oamIndex)++;
        *tileNum += 0x20;
        *vramOffset += 0x400;
    } else if (gUnk_030003C8 == 2) {
        DMA3_SET(gUnk_0851F560, &gUnk_03000EA0[*oamIndex], 0x84000002);
        DMA3_SET(gUnk_0851F568 + (gUnk_030003DE << 10), 0x06010000 + *vramOffset, 0x84000100);
        gUnk_03000EA0[*oamIndex].tileNum += *tileNum;
        gUnk_03000EA0[*oamIndex].hFlip = 1;
        gUnk_03000EA0[*oamIndex].paletteNum = 0;
        gUnk_03000EA0[*oamIndex].x = (gUnk_030003E4 >> 8) - (gUnk_030012A0 >> 1);
        gUnk_03000EA0[*oamIndex].y = (gUnk_030019AC->y >> 8) - (gUnk_03001710 >> 1);
        (*oamIndex)++;
        *tileNum += 0x20;
        *vramOffset += 0x400;
    }
}
