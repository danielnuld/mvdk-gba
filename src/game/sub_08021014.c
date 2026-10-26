#include "menu0802.h"

struct Row {
    u8 x0;
    u8 x1;
    u8 pad[0x22];
};

extern struct Row gUnk_0811C010[];
extern struct Row gUnk_0811F5F4[];
extern u16 *gUnk_0885C4C4[];
extern s8 gUnk_03000BBC;

void sub_080064D4(s32 *pos, u16 *h, u16 *dst, s32 n);
void sub_080065F4(s32 *p, s32 w, s32 h, u16 *base, s32 unused, u16 val);
void sub_08014A58(u32 a);

#define KIND gUnk_030000D8[gUnk_030000D0->x1].kind

void sub_08021014(void)
{
    s32 pos[2];

    if ((u8)(KIND - 1) <= 1 || KIND == 4 || KIND == 5) {
        if (gUnk_030000D0->x3 <= 10) {
            if (gUnk_030000D0->x9 == 0) {
                gUnk_030000D0->x3++;
                gUnk_030000D0->x9 = gUnk_0811C010[gUnk_030000D0->x3].x1;
            } else
                gUnk_030000D0->x9--;
        }
    } else if (KIND == 3) {
        if (gUnk_030000D0->x3 <= 10) {
            if (gUnk_030000D0->x9 == 0) {
                gUnk_030000D0->x3++;
                gUnk_030000D0->x9 = gUnk_0811F5F4[gUnk_030000D0->x3].x1;
            } else
                gUnk_030000D0->x9--;
        }
    }
    if (gUnk_030000D4->x14 == 0xa) {
        if ((u8)(KIND - 1) <= 1 || KIND == 4 || KIND == 5) {
            pos[0] = gUnk_030000D4->x4;
            pos[1] = 9;
            sub_080064D4(pos, gUnk_030000CC->h128, gUnk_0885C4C4[16], 5);
            sub_08071990(0x34, 8, 0x10, 0x40, 0, 0x80, 0);
        } else {
            pos[0] = gUnk_030000D4->x4;
            pos[1] = 9;
            sub_080064D4(pos, gUnk_030000CC->h130, gUnk_0885C4C4[16], 5);
            sub_08071990(0x50, 8, 0x10, 0x40, 0, 0x80, 0);
        }
    }
    if (gUnk_030000D4->x14 == gUnk_030000D4->x12) {
        if ((u8)(KIND - 1) <= 1 || KIND == 4 || KIND == 5) {
            pos[0] = gUnk_030000D4->x4;
            pos[1] = 9;
            sub_080065F4(pos, gUnk_030000CC->h128[0], gUnk_030000CC->h128[1], gUnk_0885C4C4[16], 5, 0);
            if (gUnk_03000BBC <= 0x62)
                sub_08014A58(1);
        } else {
            pos[0] = gUnk_030000D4->x4;
            pos[1] = 9;
            sub_080065F4(pos, gUnk_030000CC->h130[0], gUnk_030000CC->h130[1], gUnk_0885C4C4[16], 5, 0);
        }
    }
    if (gUnk_030000D4->x14 == 0x37) {
        if (KIND == 2 || KIND == 4 || KIND == 5) {
            pos[0] = gUnk_030000D4->x4;
            pos[1] = 9;
            sub_080064D4(pos, gUnk_030000CC->h12C, gUnk_0885C4C4[16], 5);
            sub_08071990(0x34, 8, 0x10, 0x40, 0, 0x80, 0);
        }
    }
    if (gUnk_030000D4->x14 == 0x52) {
        if (KIND == 2 || KIND == 4 || KIND == 5) {
            pos[0] = gUnk_030000D4->x4;
            pos[1] = 9;
            sub_080065F4(pos, gUnk_030000CC->h12C[0], gUnk_030000CC->h12C[1], gUnk_0885C4C4[16], 5, 0);
            if (gUnk_03000BBC <= 0x62)
                sub_08014A58(1);
        }
    }
    if (gUnk_030000D4->x14 == 0x64) {
        if ((u8)(KIND - 4) <= 1) {
            pos[0] = gUnk_030000D4->x4;
            pos[1] = 9;
            sub_080064D4(pos, gUnk_030000CC->h134, gUnk_0885C4C4[16], 5);
            sub_08071990(0x34, 8, 0x10, 0x40, 0, 0x80, 0);
        }
    }
    if (gUnk_030000D4->x14 == 0x7f) {
        if ((u8)(KIND - 4) <= 1) {
            pos[0] = gUnk_030000D4->x4;
            pos[1] = 9;
            sub_080065F4(pos, gUnk_030000CC->h134[0], gUnk_030000CC->h134[1], gUnk_0885C4C4[16], 5, 0);
            if (gUnk_03000BBC <= 0x62)
                sub_08014A58(1);
        }
    }
    if (gUnk_030000D4->x14 == 0x91) {
        if (KIND == 5) {
            pos[0] = gUnk_030000D4->x4;
            pos[1] = 9;
            sub_080064D4(pos, gUnk_030000CC->h138, gUnk_0885C4C4[16], 5);
            sub_08071990(0x34, 8, 0x10, 0x40, 0, 0x80, 0);
        }
    }
    if (gUnk_030000D4->x14 == 0xac) {
        if (KIND == 5) {
            pos[0] = gUnk_030000D4->x4;
            pos[1] = 9;
            sub_080065F4(pos, gUnk_030000CC->h138[0], gUnk_030000CC->h138[1], gUnk_0885C4C4[16], 5, 0);
            if (gUnk_03000BBC <= 0x62)
                sub_08014A58(1);
        }
    }
    if (gUnk_030000D4->x14 == 0xbe) {
        if (KIND == 5) {
            pos[0] = gUnk_030000D4->x4;
            pos[1] = 9;
            sub_080064D4(pos, gUnk_030000CC->h13C, gUnk_0885C4C4[16], 5);
            sub_08071990(0x34, 8, 0x10, 0x40, 0, 0x80, 0);
        }
    }
    if (gUnk_030000D4->x14 == 0xcf) {
        if (KIND == 5) {
            pos[0] = gUnk_030000D4->x4;
            pos[1] = 9;
            sub_080065F4(pos, gUnk_030000CC->h13C[0], gUnk_030000CC->h13C[1], gUnk_0885C4C4[16], 5, 0);
            if (gUnk_03000BBC <= 0x62)
                sub_08014A58(1);
        }
    }
    if (gUnk_030000D4->x14 >= gUnk_030000D4->x10) {
        MENU_SETSTATE(0xd);
    }
}
