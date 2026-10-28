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
        do { do { do { do { asm("" :: "r"(i)); asm("" :: "r"(i)); } while (0); } while (0); } while (0); } while (0);
        if (gUnk_03001A30[i] != 0) {
            EMIT(gUnk_03000A10.xE0, gUnk_082EAF90);
            gUnk_03000EA0[*oi].paletteNum = pal[i];
            (*oi)++;
            *vram += 0x80;
            do { do { *tile += 4; } while (0); } while (0);
            do { do { ox += 0xC; } while (0); } while (0);
            continue;
        } else if (((gUnk_03000B90[8] & 8)
                    && ((i == 0 && !(gUnk_030009D0 & 0x20)) || (i == 1 && !(gUnk_030009D0 & 0x40))
                        || (i == 2 && !(gUnk_030009D0 & 0x80))))
                   || flag == 1) {
            EMIT(gUnk_082EB1C4, gUnk_082EB1BC);
            gUnk_03000EA0[*oi].paletteNum = pal[i];
            (*oi)++;
            *vram += 0x80;
            *tile += 4;
            ox += 0xC;
            continue;
        } else if ((i == 0 && (gUnk_030009D0 & 0x20)) || (i == 1 && (gUnk_030009D0 & 0x40))
                   || (i == 2 && (gUnk_030009D0 & 0x80)) || (gUnk_03000B90[8] & 8)) {
            EMIT(gUnk_082EAF98, gUnk_082EAF90);
asm("" :: "r"(gUnk_03000EA0));
            gUnk_03000EA0[*oi].paletteNum = 8;
        } else {
            continue;
        }
        (*oi)++;
        *vram += 0x80;
        do { do { *tile += 4; } while (0); } while (0);
        do { do { ox += 0xC; } while (0); } while (0);
    }
}
