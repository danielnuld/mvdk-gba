#include "player.h"

struct HS {
    u8 x00[6];
    u8 pad06[6];
    u8 xC;
    u8 xD;
    u8 xE;
    u8 xF;
    u8 x10;
    u8 pad11[0xB];
    u32 x1C;
    u32 x20;
    u32 x24;
    u8 pad28[8];
    u8 x30;
    u8 pad31;
    u8 x32;
    u8 x33;
    u8 pad34[0x18];
    u32 x4C;
    u32 x50;
    s32 x54;
    s32 x58;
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
    s16 x80;
    u16 x82[6];
    u16 x8E[6];
    u8 pad9A[2];
    s32 x9C[6];
    u16 xB4;
    u8 padB6;
    u8 xB7;
    u8 xB8[8];
    u8 *xC0;
    u8 *xC4;
    u8 *xC8;
    u8 xCC;
    u8 padCD;
    u8 xCE;
    u8 xCF;
    u16 xD0;
    u16 xD2;
    u8 xD4;
    u8 xD5;
};

struct In {
    u32 pad[3];
    u32 x0C;
};

struct Obj {
    u8 pad[0x34];
    s8 x34;
    u8 pad35[0x4F];
    struct In *x84;
};

extern struct HS gUnk_03000A10;
extern struct OamData gUnk_03000EA0[];
extern s32 gUnk_030009C4;
extern s8 gUnk_03000B80;
extern u32 gUnk_03000B90[];
extern s8 gUnk_03000B58;
extern u8 gUnk_03001A30[];
extern u32 gUnk_03001B30[];
extern u32 gUnk_03001938;
extern struct Obj *gUnk_030019AC;
extern struct Obj *gUnk_03001C78;
extern u8 gUnk_03001BA0;
extern u8 gUnk_03001BC8;
extern u8 gUnk_03001BCC;
extern const u8 gUnk_082F0CF4[];
extern const u8 gUnk_082F0C88[];
extern const u8 gUnk_082EC748[];
extern const u8 gUnk_082E9654[][0x400];
extern const u8 gUnk_082E964C[];
extern const u8 gUnk_082E94F4[];
extern const u8 gUnk_082E94EC[];
extern const u8 gUnk_082F15F8[];
extern const u8 gUnk_082F1600[];
extern const u8 gUnk_082EC2D8[];
extern const u8 gUnk_085882C0[][0x400];
extern const u8 gUnk_085882B8[];
extern const u8 gUnk_082E8EA0[];
extern const u8 gUnk_082E92C0[];
extern const u8 gUnk_082F0BDC[];

void sub_0800A4B4(u32 x, u32 y, u16 *oi, u16 *tile, u16 *vram, s32 flag);

#define H gUnk_03000A10
#define OAM gUnk_03000EA0[*oi]

#define DMA3_SET(src, dst, ctrl)                    \
    {                                               \
        volatile u32 *DMA = (volatile u32 *)0x040000D4; \
        DMA[0] = (u32)(src);                        \
        DMA[1] = (u32)(dst);                        \
        DMA[2] = (ctrl);                            \
        DMA[2];                                     \
    }

#define SPR(src, X, Y)                                         \
    DMA3_SET(src, &gUnk_03000EA0[*oi], 0x84000002);            \
    gUnk_03000EA0[*oi].x = X;                                  \
    gUnk_03000EA0[*oi].y = Y;

#define GFX(src, ctrl) DMA3_SET(src, 0x06010000 + *vram, ctrl)

#define PAL33()                                                \
    if (H.x33 == 1)                                            \
        OAM.paletteNum = 6;                                    \
    else if (H.x33 == 2)                                       \
        OAM.paletteNum = 0xA;                                  \
    else if (H.x33 > 2)                                        \
        OAM.paletteNum = 8;

/* a power-up icon over the slot: its picture DMA'd to VRAM, then the slot sprite */
#define ICON(arr, base, src)                                      \
    {                                                          \
        GFX(gUnk_085882C0[H.arr[i]], 0x84000100);              \
        SPR(gUnk_085882B8, x - 8, y - 8);                      \
        OAM.tileNum += *tile;                                  \
        (*oi)++;                                               \
        *vram += 0x400;                                        \
        *tile += 0x20;                                         \
        SPR(src, x, y);                                        \
        if (H.arr[i] <= 6)                                     \
            OAM.tileNum = base;                                \
        else                                                   \
            OAM.tileNum = base + 8;                            \
    }

static inline void draw6(u8 *tiles, u8 x, u8 y, u16 *oamIndex, u8 pal)
{
    u8 i;

    x += 0x28;
    for (i = 0; i < 6; i++) {
        DMA3_SET(gUnk_082EC748, &gUnk_03000EA0[*oamIndex], 0x84000002);
        gUnk_03000EA0[*oamIndex].x = x - i * 8;
        gUnk_03000EA0[*oamIndex].y = y;
        gUnk_03000EA0[*oamIndex].tileNum = tiles[i] * 2 + gUnk_03001B30[1];
        gUnk_03000EA0[*oamIndex].paletteNum = pal;
        (*oamIndex)++;
    }
}

void sub_0800A810(u16 *oi, u16 *tile, u16 *vram)
{
    s32 x;
    s32 y;
    s32 i;

    if (H.x30 != 1)
        return;
    if (gUnk_030009C4 == 0x1F)
        return;

    if (H.x33 != 5) {
        y = 8;
        x = 0xB5;
        SPR(gUnk_082F0CF4, x, y);
        if (H.x33 == 6)
            OAM.paletteNum = 8;
        else
            OAM.paletteNum = 6;
        OAM.tileNum = H.x1C;
        (*oi)++;
        y = 8;
        x = 0xE0;
        SPR(gUnk_082F0C88, x, y);
        if (H.x33 == 6)
            OAM.paletteNum = 8;
        else
            OAM.paletteNum = 6;
        OAM.tileNum = H.x20;
        (*oi)++;
    }

    if (H.x33 != 0 && H.x33 != 5) {
        y = 4;
        if (H.x10 != 0) {
            x = 0xC8;
            SPR(gUnk_082EC748, x, y);
            PAL33();
            OAM.tileNum = H.x10 * 2 + gUnk_03001B30[1];
            (*oi)++;
        }
        if (H.x10 | H.xF) {
            x = 0xD0;
            SPR(gUnk_082EC748, x, y);
            PAL33();
            OAM.tileNum = H.xF * 2 + gUnk_03001B30[1];
            (*oi)++;
        }
        x = 0xD8;
        SPR(gUnk_082EC748, x, y);
        PAL33();
        OAM.tileNum = H.xE * 2 + gUnk_03001B30[1];
        (*oi)++;
    }

    if (gUnk_03000B80 == 4 && H.xD4 != 0) {
        if (H.xD2 == 0x70) {
            GFX(gUnk_082E9654[H.xCE], 0x84000100);
            SPR(gUnk_082E964C, H.xD0, H.xD2);
            OAM.tileNum += *tile;
            (*oi)++;
            *vram += 0x400;
            *tile += 0x20;
            if (H.xD5 > 0xB) {
                GFX(gUnk_082E94F4, 0x84000020);
                SPR(gUnk_082E94EC, H.xD0 + 8, H.xD2 + 0x20);
                OAM.tileNum += *tile;
                (*oi)++;
                *vram += 0x80;
                *tile += 4;
            }
        } else {
            GFX(gUnk_082E9654[H.xCE], 0x84000100);
            SPR(gUnk_082E964C, H.xD0, H.xD2 + 0x10);
            OAM.tileNum += *tile;
            (*oi)++;
            *vram += 0x400;
            *tile += 0x20;
            if (H.xD5 > 0xB) {
                GFX(gUnk_082E94F4, 0x84000020);
                SPR(gUnk_082E94EC, H.xD0 + 8, H.xD2);
                OAM.tileNum += *tile;
                OAM.vFlip = 1;
                (*oi)++;
                *vram += 0x80;
                *tile += 4;
            }
        }
    }

    if (!(gUnk_03000B90[8] & 2)) {
        x = 0x64;
        y = 0xC;
        if (!(gUnk_03000B90[8] & 1)) {
            sub_0800A4B4(x, y, oi, tile, vram, 0);
        } else if (H.xB7 <= 0xB) {
            for (i = 0; i < 3; i++) {
                if (gUnk_03001A30[i + 3] != 0) {
                    if (i == 0)
                        GFX(H.xC0, 0x84000020)
                    else if (i == 1)
                        GFX(H.xC4, 0x84000020)
                    else
                        GFX(H.xC8, 0x84000020)
                    SPR(gUnk_082F15F8, x, y);
                    OAM.tileNum += *tile;
                    OAM.paletteNum = 6;
                    (*oi)++;
                    *vram += 0x80;
                    *tile += 4;
                } else {
                    GFX(gUnk_082F1600, 0x84000020);
                    SPR(gUnk_082F15F8, x, y);
                    OAM.tileNum += *tile;
                    if (gUnk_03000B58 == 3)
                        OAM.paletteNum = 5;
                    else
                        OAM.paletteNum = 8;
                    (*oi)++;
                    *vram += 0x80;
                    *tile += 4;
                }
                x += 0x11;
            }
        }
    }

    if (gUnk_03000B90[8] & 1) {
        x = 5;
        y = 0x11;
        if (H.x61 != 0) {
            for (i = 0; i < H.x60; i++) {
                if (i < gUnk_03001BA0) {
                    SPR(gUnk_082EC2D8, x, y);
                    OAM.tileNum = H.x4C + 0x10;
                    (*oi)++;
                    x += 0xD;
                } else {
                    SPR(gUnk_082EC2D8, x, y);
                    OAM.tileNum = H.x4C;
                    (*oi)++;
                    x += 0xD;
                }
            }
            for (; i <= 5; i++) {
                if ((H.x61 >> i) & 1) {
                    ICON(x63, H.x4C, gUnk_082EC2D8);
                } else {
                    SPR(gUnk_082EC2D8, x, y);
                    OAM.tileNum = H.x4C + 8;
                }
                (*oi)++;
                x += 0xD;
            }
        } else {
            for (i = 0; i < gUnk_03001BC8 - gUnk_03001BCC; i++) {
                if (i < gUnk_03001BA0) {
                    SPR(gUnk_082EC2D8, x, y);
                    OAM.tileNum = H.x4C + 0x10;
                    (*oi)++;
                    x += 0xD;
                } else {
                    SPR(gUnk_082EC2D8, x, y);
                    OAM.tileNum = H.x4C;
                    (*oi)++;
                    x += 0xD;
                }
            }
            for (; i <= 5; i++) {
                SPR(gUnk_082EC2D8, x, y);
                OAM.tileNum = H.x4C + 8;
                (*oi)++;
                x += 0xD;
            }
        }
    } else if (gUnk_03000B90[8] & 2) {
        if (gUnk_03001938 & 0x20000) {
            x = 0x54;
            y = 0xE;
            for (i = 0; i < gUnk_030019AC->x34; i++) {
                if (H.xB4 <= i * 30) {
                    SPR(gUnk_082EC2D8, x, y);
                    OAM.tileNum = H.x4C;
                    (*oi)++;
                }
                if (H.x61 != 0 && ((H.x61 >> i) & 1)) {
                    GFX(gUnk_085882C0[H.x63[i]], 0x84000100);
                    SPR(gUnk_085882B8, x - 8, y - 8);
                    OAM.tileNum += *tile;
                    (*oi)++;
                    *vram += 0x400;
                    *tile += 0x20;
                    if (H.x63[i] <= 6) {
                        SPR(gUnk_082EC2D8, x, y);
                        OAM.tileNum = H.x4C;
                        (*oi)++;
                    }
                }
                if (H.x9C[i] <= 0x100) {
                    SPR(gUnk_082EC748, H.x82[i], H.x8E[i]);
                    OAM.tileNum = gUnk_03001B30[1];
                    (*oi)++;
                    SPR(gUnk_082EC748, H.x82[i] - 6, H.x8E[i]);
                    OAM.tileNum = gUnk_03001B30[1];
                    (*oi)++;
                    SPR(gUnk_082EC748, H.x82[i] - 0xC, H.x8E[i]);
                    OAM.tileNum = gUnk_03001B30[1];
                    (*oi)++;
                    SPR(gUnk_082EC748, H.x82[i] - 0x12, H.x8E[i]);
                    if (i == 5)
                        OAM.tileNum = gUnk_03001B30[1] + 0xA;
                    else
                        OAM.tileNum = gUnk_03001B30[1] + 2;
                    (*oi)++;
                }
                x -= 0xD;
            }
            for (i = gUnk_030019AC->x34; i < gUnk_03001BA0; i++) {
                SPR(gUnk_082EC2D8, x, y);
                OAM.tileNum = H.x4C + 8;
                (*oi)++;
                x -= 0xD;
            }
            x = 0x8C;
            for (i = 0; i < 4; i++) {
                SPR(gUnk_082E8EA0, x, y);
                OAM.tileNum = H.x50 + 8;
                (*oi)++;
                x += 0xD;
            }
            y = 0xD;
            x = 0x68;
            SPR(gUnk_082E92C0, x, y);
            OAM.tileNum = H.x5C;
            (*oi)++;
        } else {
            if (H.x7E <= 0x19) {
                x = 0x54;
                y = 0xE;
                for (i = 0; i < gUnk_03001BA0; i++) {
                    SPR(gUnk_082EC2D8, x, y);
                    OAM.tileNum = H.x4C;
                    (*oi)++;
                    if (H.x7E > 0xC)
                        x += 0xD - H.x7E;
                }
                x = 0x8C;
                for (i = 0; i < 4; i++) {
                    SPR(gUnk_082EC2D8, x, y);
                    OAM.tileNum = H.x50;
                    (*oi)++;
                    if (H.x7E <= 0xC)
                        x += H.x7E;
                    else
                        x += 0xD;
                }
            } else {
                x = 0x54;
                y = 0xE;
                if (H.x61 != 0 || (gUnk_030019AC->x84->x0C & 0x1000000)) {
                    if (!(gUnk_030019AC->x84->x0C & 0x1000000)) {
                        for (i = 0; i < gUnk_030019AC->x34; i++) {
                            SPR(gUnk_082EC2D8, x, y);
                            OAM.tileNum = H.x4C;
                            (*oi)++;
                            x -= 0xD;
                        }
                    } else {
                        i = 0;
                    }
                    for (; i < gUnk_03001BA0; i++) {
                        if ((H.x61 >> i) & 1) {
                            ICON(x63, H.x4C, gUnk_082EC2D8);
                        } else {
                            SPR(gUnk_082EC2D8, x, y);
                            OAM.tileNum = H.x4C + 8;
                        }
                        (*oi)++;
                        x -= 0xD;
                    }
                } else {
                    for (i = 0; i < gUnk_030019AC->x34; i++) {
                        SPR(gUnk_082EC2D8, x, y);
                        OAM.tileNum = H.x4C;
                        (*oi)++;
                        x -= 0xD;
                    }
                    for (; i < gUnk_03001BA0; i++) {
                        SPR(gUnk_082EC2D8, x, y);
                        OAM.tileNum = H.x4C + 8;
                        (*oi)++;
                        x -= 0xD;
                    }
                }
                x = 0x8C;
                if (H.x62 != 0) {
                    for (i = 0; i < gUnk_03001C78->x34; i++) {
                        SPR(gUnk_082E8EA0, x, y);
                        OAM.tileNum = H.x50;
                        (*oi)++;
                        x += 0xD;
                    }
                    for (; i <= 3; i++) {
                        if ((H.x62 >> i) & 1) {
                            ICON(x6F, H.x50, gUnk_082E8EA0);
                        } else {
                            SPR(gUnk_082E8EA0, x, y);
                            OAM.tileNum = H.x50 + 8;
                        }
                        (*oi)++;
                        x += 0xD;
                    }
                } else {
                    for (i = 0; i < gUnk_03001C78->x34; i++) {
                        SPR(gUnk_082E8EA0, x, y);
                        OAM.tileNum = H.x50;
                        (*oi)++;
                        x += 0xD;
                    }
                    for (; i <= 3; i++) {
                        SPR(gUnk_082E8EA0, x, y);
                        OAM.tileNum = H.x50 + 8;
                        (*oi)++;
                        x += 0xD;
                    }
                }
            }
            y = 0xD;
            x = 0x68;
            SPR(gUnk_082E92C0, x, y);
            OAM.tileNum = H.x5C;
            (*oi)++;
        }
    }

    y = 4;
    x = 0x4E;
    SPR(gUnk_082F0BDC, x, y);
    OAM.paletteNum = 6;
    OAM.tileNum = H.x24;
    (*oi)++;
    draw6(H.x00, 0x6E, 1, oi, 6);
}
