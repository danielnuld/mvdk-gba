/* NONMATCHING (diff 32 lines, was 276; same size as the ROM): entry as in the ROM (vram copied from its stack slot into
 * sb by a u16 *vram = vram_ local, y copied to a spilled oy after ox, the flag byte tested by direct global reads).
 * Round 10: 4-level do-while on `*tile += 4` and on `ox += 0xC` plus 1 level on `*vram += 0x80` give every ROM
 * register (tile r7, ox r6, i r8, vram sb, pal sl, gUnk_03000EA0 ip). Left: only the reload registers of the second and
 * third if-chains (`mov rX, r8` for i and the `ldr rX, =gUnk_030009D0` reloads) are rotated by one: the ROM loads the
 * B90 word through r2 in the second chain. Reading it as ((u8 *)gUnk_03000B90)[0x20] fixes the second chain (diff 20)
 * but is ldrb and a different pool word. Tried: volatile / aliased extern / statement-expression reads of
 * gUnk_03000B90[8], the tail duplicated into each arm (worse).
 * Round 11: `!= 0` / `!i` / `if (A30[i])` forms of the chain tests: no change (32); B90 read as a byte in the n test or the third chain: 150/58.
 * Round 12 (diff 14): the chain reload registers follow reload1's round-robin (last_spill_reg) across insns, including
 * insns later deleted by cross-jumping. Duplicating the loop tail into the first arm (+ continue; cross-jumped away)
 * puts its `mov r1, sb` reload before the second chain: second chain matches; the vram do-while had to go (priority).
 * Left: the third chain is one rotation behind (needs the same in the second arm). Tail (or `(*oi)++; *vram += 0x80;
 * goto rest;`) in the second arm fixes the chain but vram (19 refs) then outranks i (r8/sb swap, 34); raising i with
 * asm refs overshoots the gUnk_03000EA0 pseudo (66); both arms partial (220), tile/ox/vram level grid (34-182). */
#include "player.h"

struct HS {
    u8 pad[0xE0];
    u32 xE0;
};
extern struct HS gUnk_03000A10;
extern struct OamData gUnk_03000EA0[];
extern s8 gUnk_03000B80;
extern u32 gUnk_03000B90[];
extern u8 gUnk_030009D0;
extern u8 gUnk_03001A30[];
extern const u8 gUnk_08076387[];
extern const u8 gUnk_082EAF90[];
extern const u8 gUnk_082EAF98[];
extern const u8 gUnk_082EB1BC[];
extern const u8 gUnk_082EB1C4[];

void *memcpy(void *, const void *, u32);

#define DMA3_SET(src, dst, ctrl)                    {     volatile u32 *dma = (volatile u32 *)0x040000D4;   dma[0] = (u32)(src);                            dma[1] = (u32)(dst);                            dma[2] = (ctrl);                                dma[2];                                     }

#define EMIT(SRC1, SRC2)                                                        DMA3_SET(SRC1, 0x06010000 + *vram, 0x84000020);                             DMA3_SET(SRC2, &gUnk_03000EA0[*oi], 0x84000002);                            gUnk_03000EA0[*oi].x = ox;                                                  gUnk_03000EA0[*oi].y = oy;                                                   gUnk_03000EA0[*oi].tileNum += *tile;

void sub_0800A4B4(u32 x, u32 y, u16 *oi, u16 *tile, u16 *vram_, s32 flag)
{
    u16 *vram = vram_;
    u8 pal[3];
    s32 n;
    s32 i;
    s32 ox;
    s32 oy;

    memcpy(pal, gUnk_08076387, 3);
    n = 0;
    if (gUnk_03000B80 == 5) return;
    if (gUnk_03000B90[8] & 8) {
        n = 3;
    } else {
        if (gUnk_030009D0 & 0x20) n = 1;
        if (gUnk_030009D0 & 0x40) n++;
        if (gUnk_030009D0 & 0x80) n++;
    }
    ox = x + (3 - n) * 6;
    oy = y;
    for (i = 0; i < 3; i++) {
        if (gUnk_03001A30[i] != 0) {
            EMIT(gUnk_03000A10.xE0, gUnk_082EAF90);
            gUnk_03000EA0[*oi].paletteNum = pal[i];
            (*oi)++;
            *vram += 0x80;
            do { do { do { do { *tile += 4; } while (0); } while (0); } while (0); } while (0);
            do { do { do { do { ox += 0xC; } while (0); } while (0); } while (0); } while (0);
            continue;
        } else if (((gUnk_03000B90[8] & 8)
                    && ((i == 0 && !(gUnk_030009D0 & 0x20)) || (i == 1 && !(gUnk_030009D0 & 0x40))
                        || (i == 2 && !(gUnk_030009D0 & 0x80))))
                   || flag == 1) {
            EMIT(gUnk_082EB1C4, gUnk_082EB1BC);
            gUnk_03000EA0[*oi].paletteNum = pal[i];
        } else if ((i == 0 && (gUnk_030009D0 & 0x20)) || (i == 1 && (gUnk_030009D0 & 0x40))
                   || (i == 2 && (gUnk_030009D0 & 0x80)) || (gUnk_03000B90[8] & 8)) {
            EMIT(gUnk_082EAF98, gUnk_082EAF90);
            gUnk_03000EA0[*oi].paletteNum = 8;
        } else {
            continue;
        }
        (*oi)++;
        *vram += 0x80;
        do { do { do { do { *tile += 4; } while (0); } while (0); } while (0); } while (0);
        do { do { do { do { ox += 0xC; } while (0); } while (0); } while (0); } while (0);
    }
}
